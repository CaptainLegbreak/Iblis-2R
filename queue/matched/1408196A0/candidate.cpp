// Blizzard::Telemetry::FileOptions::~FileOptions, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FileOptions* FileOptions_default_instance_;   // 0x0000000141DEA160
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::FileOptions::SharedDtor() {
  if (telemetry_message_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete telemetry_message_;
  }
  if (this != FileOptions_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::FileOptions::~FileOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.FileOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::FileOptions::FileOptions() {}

// 0x00000001408196A0 thunk vdtor:Blizzard::Telemetry::FileOptions
