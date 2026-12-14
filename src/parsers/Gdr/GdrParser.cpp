#include "GdrParser.hpp"
#include "../Core/SchemaParser.hpp"
#include "../Core/MsgPackDecoder.hpp"
#include <Geode/utils/file.hpp>

using namespace geode::prelude;

Result<Replay> GdrParser::parse(asp::fs::Path const& path) {
    auto readResult = file::readBinary(path);
    if (!readResult) return Err(fmt::format("Failed To Read File: {}", readResult.unwrapErr()));

    auto decodeResult = MsgPackDecoder::decode(readResult.unwrap());
    if (!decodeResult) return Err("Failed To Decode Msgpack: " + decodeResult.unwrapErr());

    auto root = decodeResult.unwrap();
    auto fileName = path.filename() ? std::string(path.filename()->string()) : std::string{};
    return Ok(SchemaParser::makeReplay(root, ReplayFileFormat::Gdr, fileName));
}
