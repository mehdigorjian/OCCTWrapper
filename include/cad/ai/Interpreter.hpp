#pragma once
#include "cad/ai/PromptSchema.hpp"
#include "cad/param/Document.hpp"

namespace cad::ai {

class Interpreter {
public:
    cad::param::Document to_document(const DesignProgram& program) const;
};

} // namespace cad::ai
