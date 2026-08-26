#include "GdrWriter.hpp"
#include "../../parsers/Core/MsgPackEncoder.hpp"
#include <matjson.hpp>
#include <Geode/utils/file.hpp>

using namespace geode::prelude;

Result<> GdrWriter::write(Replay const& replay, std::filesystem::path const& path) {
    auto root = matjson::Value::object();
    root["author"] = replay.author;

    auto bot = matjson::Value::object();
    bot["name"] = replay.botName;
    bot["version"] = replay.botVersion;
    root["bot"] = bot;

    root["description"] = replay.description;
    root["coins"] = replay.coins;
    root["seed"] = replay.seed;
    root["ldm"] = replay.ldm;
    root["gameVersion"] = replay.gameVersion;
    root["framerate"] = replay.frameRate;

    auto level = matjson::Value::object();
    level["id"] = replay.levelId;
    level["name"] = replay.levelName;
    root["level"] = level;

    root["duration"] = replay.duration / 1000.0;

    auto inputs = matjson::Value::array();
    for (auto& frame : replay.frames) {
        auto entry = matjson::Value::object();
        entry["frame"] = frame.frameNum;
        entry["btn"] = frame.button;
        entry["down"] = frame.down;
        entry["2p"] = frame.player2;
        inputs.push(entry);
    }
    root["inputs"] = inputs;

    auto bytes = MsgPackEncoder::encode(root);
    return file::writeBinary(path, bytes);
}