#pragma once
#include "../../Replay.hpp"
#include <Geode/Result.hpp>
#include <filesystem>

using namespace geode::prelude;

class GdrWriter {
public:
    static Result<> write(Replay const& replay, std::filesystem::path const& path);
};