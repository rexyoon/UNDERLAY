#pragma once
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include "library/PropertyValue.h"

namespace underlay::library {
using Json = nlohmann::ordered_json;
void ParseProperties(const Json& properties, std::vector<PropertyDef>& out, std::vector<std::string>& errors);

} 