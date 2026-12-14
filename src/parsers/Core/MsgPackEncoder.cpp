#include "MsgPackEncoder.hpp"
#include <cstring>

namespace {

class MsgPackWriter {
public:
    void writeU8(uint8_t v) { m_data.push_back(v); }

    void writeBigEndian(uint64_t value, size_t len) {
        for (size_t i = 0; i < len; i++) {
            m_data.push_back((value >> (8 * (len - 1 - i))) & 0xFF);
        }
    }

    void writeString(std::string const& str) {
        writeU8(0xdb);
        writeBigEndian(str.size(), 4);
        m_data.insert(m_data.end(), str.begin(), str.end());
    }

    void writeValue(matjson::Value const& value) {
        if (value.isNull()) {
            writeU8(0xc0);
        } else if (value.isBool()) {
            writeU8(value.asBool().unwrapOr(false) ? 0xc3 : 0xc2);
        } else if (value.isString()) {
            writeString(value.asString().unwrapOr(""));
        } else if (value.isNumber()) {
            if (value.isExactlyDouble()) {
                writeU8(0xcb);
                double d = value.asDouble().unwrapOr(0.0);
                uint64_t bits;
                std::memcpy(&bits, &d, sizeof(bits));
                writeBigEndian(bits, 8);
            } else if (value.isExactlyUInt()) {
                writeU8(0xcf);
                writeBigEndian(value.asUInt().unwrapOr(0), 8);
            } else {
                auto signedVal = value.asInt().unwrapOr(0);
                writeU8(0xd3);
                writeBigEndian(static_cast<uint64_t>(signedVal), 8);
            }
        } else if (value.isArray()) {
            writeU8(0xdd);
            writeBigEndian(value.size(), 4);
            for (auto& entry : value) {
                writeValue(entry);
            }
        } else if (value.isObject()) {
            writeU8(0xdf);
            writeBigEndian(value.size(), 4);
            for (auto& entry : value) {
                writeString(entry.getKey().value_or(""));
                writeValue(entry);
            }
        }
    }
    ByteVector m_data;
};

}

ByteVector MsgPackEncoder::encode(matjson::Value const& value) {
    MsgPackWriter writer;
    writer.writeValue(value);
    return writer.m_data;
}
