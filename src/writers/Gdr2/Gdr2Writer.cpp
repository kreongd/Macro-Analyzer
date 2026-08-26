#include "Gdr2Writer.hpp"
#include <Geode/utils/file.hpp>
#include <cstring>
#include <cstdint>

using namespace geode::prelude;

namespace {

void writeVarint(std::vector<uint8_t>& out, uint64_t value) {
    do {
        uint8_t byte = value & 0x7f;
        value >>= 7;
        if (value != 0) byte |= 0x80;
        out.push_back(byte);
    } while(value != 0);
}

void writeString(std::vector<uint8_t>& out, std::string const& str) {
    writeVarint(out, str.size());
    out.insert(out.end(), str.begin(), str.end());
}

void writeFloat32(std::vector<uint8_t>& out, float value) {
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    out.push_back((bits >> 24) & 0xFF);
    out.push_back((bits >> 16) & 0xFF);
    out.push_back((bits >> 8) & 0xFF);
    out.push_back(bits & 0xFF);
}

void writeFloat64(std::vector<uint8_t>& out, double value) {
    uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    for (int i = 7; i >= 0; i--) {
        out.push_back((bits >> (8 * i)) & 0xFF);
    }
}

}

Result<> Gdr2Writer::write(Replay const& replay, std::filesystem::path const& path) {
    std::vector<uint8_t> out;

    out.push_back('G');
    out.push_back('D');
    out.push_back('R');

    writeVarint(out, 2);
    writeString(out, "");
    writeString(out, replay.author);
    writeString(out, replay.description);
    writeFloat32(out, (float)(replay.duration / 1000.0));
    writeVarint(out, (uint64_t)replay.gameVersion);
    writeFloat64(out, replay.frameRate);
    writeVarint(out, (uint64_t)replay.seed);
    writeVarint(out, (uint64_t)replay.coins);
    writeVarint(out, replay.ldm ? 1 : 0);
    writeVarint(out, replay.platformer ? 1 : 0);
    writeString(out, replay.botName);

    uint64_t botVersion = 0;
    try {
        botVersion = std::stoull(replay.botVersion);
    } catch (...) {
        botVersion = 0;
    }
    writeVarint(out, botVersion);

    writeVarint(out, (uint64_t)replay.levelId);
    writeString(out, replay.levelName);
    writeVarint(out, 0); //Extension Size

    writeVarint(out, replay.deaths.size());
    int prevDeath = 0;
    for (int d : replay.deaths) {
        writeVarint(out, (uint64_t)(d - prevDeath));
        prevDeath = d;
    }
    writeVarint(out, replay.frames.size());

    size_t p1Remaining = 0;
    for (auto& frame : replay.frames) {
        if (frame.player2) break;
        p1Remaining++;
    }
    writeVarint(out, p1Remaining);

    uint64_t p = 0;
    for (size_t i = 0; i < replay.frames.size(); i++) {
        auto& frame = replay.frames[i];
        uint64_t frameNum = (uint64_t)frame.frameNum;
        uint64_t delta = frameNum - p;

        uint64_t packed;
        if (replay.platformer) {
            packed = (delta << 3) | ((uint64_t)(frame.button & 3) << 1) | (frame.down ? 1ull : 0ull);
        } else {
            packed = (delta << 1) | (frame.down ? 1ull : 0ull);
        }
        writeVarint(out, packed);

        p = frameNum;
        if (i + 1 == p1Remaining) {
            p = 0;
        }
    }
    return file::writeBinary(path, out);
}