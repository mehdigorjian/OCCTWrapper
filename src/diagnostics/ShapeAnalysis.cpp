#include "cad/diagnostics/ShapeAnalysis.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <utility>

#include <BRepBndLib.hxx>
#include <BRepCheck_Analyzer.hxx>
#include <BRepGProp.hxx>
#include <BRep_Tool.hxx>
#include <Bnd_Box.hxx>
#include <GProp_GProps.hxx>
#include <Standard_Failure.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Shape.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/ShapeData.hpp"

namespace cad::diagnostics
{
    namespace
    {

        const TopoDS_Shape &occ_shape(const Shape &shape)
        {
            if (shape.is_null())
            {
                throw core::InvalidArgumentError("Operation received a null shape.");
            }
            return shape.rep_handle()->shape();
        }

        std::size_t count_subshapes(const TopoDS_Shape &shape, TopAbs_ShapeEnum type)
        {
            std::size_t count = 0;
            for (TopExp_Explorer explorer(shape, type); explorer.More(); explorer.Next())
            {
                ++count;
            }
            return count;
        }

        void add_tolerance_sample(ToleranceStats &stats, double value)
        {
            stats.max = std::max(stats.max, value);
            stats.mean += value;
            ++stats.samples;
        }

        ToleranceStats collect_tolerances(const TopoDS_Shape &shape)
        {
            ToleranceStats stats;

            for (TopExp_Explorer explorer(shape, TopAbs_VERTEX); explorer.More(); explorer.Next())
            {
                add_tolerance_sample(stats, BRep_Tool::Tolerance(TopoDS::Vertex(explorer.Current())));
            }
            for (TopExp_Explorer explorer(shape, TopAbs_EDGE); explorer.More(); explorer.Next())
            {
                add_tolerance_sample(stats, BRep_Tool::Tolerance(TopoDS::Edge(explorer.Current())));
            }
            for (TopExp_Explorer explorer(shape, TopAbs_FACE); explorer.More(); explorer.Next())
            {
                add_tolerance_sample(stats, BRep_Tool::Tolerance(TopoDS::Face(explorer.Current())));
            }

            if (stats.samples > 0)
            {
                stats.mean /= static_cast<double>(stats.samples);
            }
            return stats;
        }

        BoundingBox compute_bounds(const TopoDS_Shape &shape)
        {
            Bnd_Box box;
            BRepBndLib::Add(shape, box);
            BoundingBox out;
            if (box.IsVoid())
            {
                return out;
            }
            Standard_Real xmin = 0.0, ymin = 0.0, zmin = 0.0;
            Standard_Real xmax = 0.0, ymax = 0.0, zmax = 0.0;
            box.Get(xmin, ymin, zmin, xmax, ymax, zmax);
            out.valid = true;
            out.min = Point3{xmin, ymin, zmin};
            out.max = Point3{xmax, ymax, zmax};
            return out;
        }

        ShapeCounts compute_counts(const TopoDS_Shape &shape)
        {
            ShapeCounts counts;
            counts.vertices = count_subshapes(shape, TopAbs_VERTEX);
            counts.edges = count_subshapes(shape, TopAbs_EDGE);
            counts.wires = count_subshapes(shape, TopAbs_WIRE);
            counts.faces = count_subshapes(shape, TopAbs_FACE);
            counts.shells = count_subshapes(shape, TopAbs_SHELL);
            counts.solids = count_subshapes(shape, TopAbs_SOLID);
            counts.compounds = count_subshapes(shape, TopAbs_COMPOUND);
            return counts;
        }

        void append_issue(
            ShapeReport &report,
            IssueSeverity severity,
            IssueCode code,
            std::string message,
            int subshape_index = -1)
        {
            report.issues.push_back(ShapeIssue{severity, code, std::move(message), subshape_index});
        }

        void check_degenerate_edges(const TopoDS_Shape &shape, ShapeReport &report)
        {
            int index = 0;
            for (TopExp_Explorer explorer(shape, TopAbs_EDGE); explorer.More(); explorer.Next(), ++index)
            {
                const auto edge = TopoDS::Edge(explorer.Current());
                if (BRep_Tool::Degenerated(edge))
                {
                    append_issue(
                        report,
                        IssueSeverity::Warning,
                        IssueCode::DegenerateEdge,
                        "Degenerate edge detected.",
                        index);
                }
            }
        }

    } // namespace

    bool ShapeReport::ok() const noexcept
    {
        if (!valid_brep)
        {
            return false;
        }
        return std::none_of(issues.begin(), issues.end(), [](const ShapeIssue &issue)
                            { return issue.severity == IssueSeverity::Error; });
    }

    std::string ShapeReport::summary() const
    {
        std::ostringstream out;
        out << label << ": " << (ok() ? "OK" : "Needs attention")
            << " | V=" << counts.vertices
            << " E=" << counts.edges
            << " F=" << counts.faces
            << " Solids=" << counts.solids
            << " | area=" << surface_area
            << " volume=" << volume
            << " | max_tol=" << tolerances.max
            << " | issues=" << issues.size();
        return out.str();
    }

    ShapeReport analyze(const Shape &shape, const AnalysisOptions &options)
    {
        ShapeReport report;
        report.label = shape.debug_label();

        if (shape.is_null())
        {
            append_issue(report, IssueSeverity::Error, IssueCode::NullShape, "Shape is null.");
            return report;
        }

        try
        {
            const TopoDS_Shape &s = occ_shape(shape);
            report.counts = compute_counts(s);
            report.bounds = compute_bounds(s);
            report.tolerances = collect_tolerances(s);

            BRepCheck_Analyzer analyzer(s, Standard_True);
            report.valid_brep = analyzer.IsValid();
            if (!report.valid_brep)
            {
                append_issue(report, IssueSeverity::Error, IssueCode::InvalidBRep, "OCCT BRepCheck_Analyzer reported an invalid shape.");
            }

            if (report.counts.total_topology() == 0)
            {
                append_issue(report, IssueSeverity::Error, IssueCode::EmptyTopology, "Shape contains no discoverable topology.");
            }

            if (report.tolerances.samples > 0 && report.tolerances.max > options.max_allowed_tolerance.mm())
            {
                append_issue(
                    report,
                    IssueSeverity::Warning,
                    IssueCode::ExcessiveTolerance,
                    "Shape contains tolerances above the configured threshold.");
            }

            if (options.compute_global_properties)
            {
                GProp_GProps surface_props;
                BRepGProp::SurfaceProperties(s, surface_props);
                report.surface_area = surface_props.Mass();

                GProp_GProps volume_props;
                BRepGProp::VolumeProperties(s, volume_props);
                report.volume = volume_props.Mass();

                if (report.counts.faces > 0 && report.surface_area <= options.min_area)
                {
                    append_issue(report, IssueSeverity::Warning, IssueCode::ZeroArea, "Computed surface area is near zero.");
                }
                if (report.counts.solids > 0 && std::abs(report.volume) <= options.min_volume)
                {
                    append_issue(report, IssueSeverity::Warning, IssueCode::ZeroVolume, "Computed solid volume is near zero.");
                }
            }

            if (options.check_degenerate_edges)
            {
                check_degenerate_edges(s, report);
            }
        }
        catch (const Standard_Failure &e)
        {
            append_issue(report, IssueSeverity::Error, IssueCode::InvalidBRep, e.GetMessageString());
        }

        return report;
    }

    bool is_valid(const Shape &shape)
    {
        return analyze(shape).ok();
    }

    void throw_if_invalid(const Shape &shape, const AnalysisOptions &options)
    {
        const auto report = analyze(shape, options);
        if (!report.ok())
        {
            throw core::TopologyError(report.summary());
        }
    }

    const char *to_string(IssueSeverity severity) noexcept
    {
        switch (severity)
        {
        case IssueSeverity::Info:
            return "info";
        case IssueSeverity::Warning:
            return "warning";
        case IssueSeverity::Error:
            return "error";
        }
        return "unknown";
    }

    const char *to_string(IssueCode code) noexcept
    {
        switch (code)
        {
        case IssueCode::NullShape:
            return "NullShape";
        case IssueCode::InvalidBRep:
            return "InvalidBRep";
        case IssueCode::EmptyTopology:
            return "EmptyTopology";
        case IssueCode::DegenerateEdge:
            return "DegenerateEdge";
        case IssueCode::DegenerateFace:
            return "DegenerateFace";
        case IssueCode::ExcessiveTolerance:
            return "ExcessiveTolerance";
        case IssueCode::ZeroArea:
            return "ZeroArea";
        case IssueCode::ZeroVolume:
            return "ZeroVolume";
        }
        return "Unknown";
    }

} // namespace cad::diagnostics
