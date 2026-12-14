#pragma once
#include <Geode/Result.hpp>
#include <Geode/utils/file.hpp>
#include "../../Replay.hpp"

using namespace geode::prelude;

namespace JsonParser {
    Result<Replay> parse(asp::fs::Path const& path);
}
