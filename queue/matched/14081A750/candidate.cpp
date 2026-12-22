// Blizzard::Telemetry::LogMessageOptions::~LogMessageOptions, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogMessageOptions* LogMessageOptions_default_instance_;   // 0x0000000141DEA148
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::LogMessageOptions::SharedDtor() {
  if (grok_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete grok_;
  }
  if (this != LogMessageOptions_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::LogMessageOptions::~LogMessageOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.LogMessageOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::LogMessageOptions::LogMessageOptions() {}

// 0x000000014081A750 thunk vdtor:Blizzard::Telemetry::LogMessageOptions
