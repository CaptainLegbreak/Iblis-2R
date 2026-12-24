// Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::New, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  respec_method_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::CompletedRespec_RespecDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CompletedRespec.RespecDetails)
}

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

// 0x0000000140D67CB0
Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails* Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::New() const {
  return new CompletedRespec_RespecDetails;
}
