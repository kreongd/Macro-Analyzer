#pragma once
#include <Geode/utils/general.hpp>
#include <matjson.hpp>

using namespace geode;

namespace MsgPackEncoder {
    ByteVector encode(matjson::Value const& value);
}
