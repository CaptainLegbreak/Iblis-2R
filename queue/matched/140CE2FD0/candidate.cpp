// Blizzard::Telemetry::Fenway::Client::CompletedRespec::mutable_respec_details, as protoc wrote it in game_completed_respec.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_CompletedRespec_respec_details
#include "game_completed_respec.pb.h"
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CompletedRespec_RespecDetails* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141CFC640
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

// 0x0000000140CE2FD0
::Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails* Blizzard::Telemetry::Fenway::Client::CompletedRespec::mutable_respec_details() {
  set_has_respec_details();
  if (respec_details_ == NULL) respec_details_ = new ::Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.CompletedRespec.respec_details)
  return respec_details_;
}
