// Blizzard::Telemetry::Fenway::Client::StatEntry::~StatEntry, as protoc wrote it in common_stat_entry.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::StatEntry::StatEntry() {}

// 0x0000000140758410 thunk vdtor:Blizzard::Telemetry::Fenway::Client::StatEntry
