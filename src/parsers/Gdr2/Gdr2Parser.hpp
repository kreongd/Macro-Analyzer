#pragma once
#include <Geode/Result.hpp>
#include <Geode/utils/file.hpp>
#include "../../Replay.hpp"

using namespace geode;

namespace Gdr2Parser {
    Result<Replay> parse(asp::fs::Path const& path);
}
