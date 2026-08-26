#pragma once
#include "../../Replay.hpp"
#include <Geode/Result.hpp>
#include <filesystem>

using namespace geode::prelude;

class Gdr2Writer {
public:
    static Result<> write(Replay const& replay, std::filesystem::path const& path);
};