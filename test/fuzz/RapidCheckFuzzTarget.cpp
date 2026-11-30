#include <cstddef>
#include <cstdint>
#include <string>

#include "detail/MapParser.h"
#include "detail/ParseException.h"
#include "detail/StringSerialization.h"
#include "rapidcheck/Random.h"
#include "rapidcheck/detail/Configuration.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  const std::string input(reinterpret_cast<const char *>(data), size);

  try {
    const auto parsed = rc::detail::parseMap(input);
    const auto rendered = rc::detail::mapToString(parsed);
    (void)rc::detail::parseMap(rendered);
  } catch (const rc::detail::ParseException &) {
  }

  try {
    const auto config = rc::detail::configFromString(input);
    (void)rc::detail::configToString(config);
  } catch (const rc::detail::ConfigurationException &) {
  } catch (const rc::detail::ParseException &) {
  }

  try {
    const auto repro = rc::detail::stringToReproduceMap(input);
    (void)rc::detail::reproduceMapToString(repro);
  } catch (const rc::detail::ParseException &) {
  }

  if (size >= sizeof(uint64_t)) {
    uint64_t seed = 0;
    for (size_t i = 0; i < sizeof(uint64_t); ++i) {
      seed = (seed << 8) | static_cast<uint64_t>(data[i]);
    }
    rc::Random rng(seed);
    auto child = rng.split();
    (void)rng.next();
    (void)child.next();
  }

  return 0;
}
