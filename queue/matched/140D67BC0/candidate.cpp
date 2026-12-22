// Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::~CompletedRespec_RespecDetails, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CompletedRespec_RespecDetails* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141DEB870
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::SharedDtor() {
  if (respec_method_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete respec_method_;
  }
  if (this != CompletedRespec_RespecDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::~CompletedRespec_RespecDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CompletedRespec.RespecDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::CompletedRespec_RespecDetails() {}

// 0x0000000140D67BC0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails
