#include "JsonParser.hpp"
#include "../Core/SchemaParser.hpp"
#include <Geode/utils/file.hpp>
#include <matjson.hpp>

using namespace geode::prelude;

Result<Replay> JsonParser::parse(asp::fs::Path const& path) {
    auto textResult = file::readString(path);
    if (!textResult) return Err(fmt::format("Failed To Read File: {}", textResult.unwrapErr()));

    auto jsonResult = matjson::parse(textResult.unwrap());
    if (!jsonResult) return Err("Failed To Parse JSON: " + std::string(jsonResult.unwrapErr()));

    auto root = jsonResult.unwrap();
    auto fileName = path.filename() ? std::string(path.filename()->string()) : std::string{};
    return Ok(SchemaParser::makeReplay(root, ReplayFileFormat::Json, fileName));
}
