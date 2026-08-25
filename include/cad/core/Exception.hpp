#pragma once
#include <stdexcept>
#include <string>

namespace cad::core {

class CadError : public std::runtime_error {
public:
    explicit CadError(const std::string& what_arg) : std::runtime_error(what_arg) {}
};

class InvalidArgumentError : public CadError {
public:
    using CadError::CadError;
};

class GeometryError : public CadError {
public:
    using CadError::CadError;
};

class TopologyError : public CadError {
public:
    using CadError::CadError;
};

class KernelOperationError : public CadError {
public:
    using CadError::CadError;
};

class EvaluationError : public CadError {
public:
    using CadError::CadError;
};

class NotImplementedError : public CadError {
public:
    using CadError::CadError;
};

} // namespace cad::core
