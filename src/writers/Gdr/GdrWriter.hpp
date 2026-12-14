#pragma once
#include "../../Replay.hpp"
#include <Geode/Result.hpp>
#include <Geode/utils/file.hpp>

using namespace geode::prelude;

class GdrWriter {
public:
    static Result<> write(Replay const& replay, asp::fs::Path const& path);
};
