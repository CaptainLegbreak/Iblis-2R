// Blizzard::Telemetry::FileOptions::New, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FileOptions* FileOptions_default_instance_;   // 0x0000000141DEA160
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::FileOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  telemetry_message_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::FileOptions::FileOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.FileOptions)
}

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

// 0x0000000140819790
Blizzard::Telemetry::FileOptions* Blizzard::Telemetry::FileOptions::New() const {
  return new FileOptions;
}
