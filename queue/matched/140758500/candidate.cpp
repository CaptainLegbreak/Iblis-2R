// Blizzard::Telemetry::Fenway::Client::StatEntry::New, as protoc wrote it in common_stat_entry.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "common_stat_entry.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static StatEntry* StatEntry_default_instance_;   // 0x0000000141DDCEB0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::StatEntry::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = 0u;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_ = GOOGLE_LONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::StatEntry::StatEntry()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.StatEntry)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::StatEntry::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != StatEntry_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::StatEntry::~StatEntry() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.StatEntry)
  SharedDtor();
}

// 0x0000000140758500
Blizzard::Telemetry::Fenway::Client::StatEntry* Blizzard::Telemetry::Fenway::Client::StatEntry::New() const {
  return new StatEntry;
}
