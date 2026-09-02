#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class ShaderCache {
public:
    CCGLProgram* getProgram(std::string_view name);

    CCGLProgram* createShader(std::string_view name);

    static ShaderCache* get();
};