#pragma once
#include <stdexcept>
#include <string>

class PlannerError : public std::runtime_error {
public:
    explicit PlannerError(const std::string& text) : std::runtime_error(text) {}
};

class InputError : public PlannerError {
public:
    explicit InputError(const std::string& text) : PlannerError(text) {}
};

class FoundError : public PlannerError {
public:
    explicit FoundError(const std::string& text) : PlannerError(text) {}
};

class FileError : public PlannerError {
public:
    explicit FileError(const std::string& text) : PlannerError(text) {}
};