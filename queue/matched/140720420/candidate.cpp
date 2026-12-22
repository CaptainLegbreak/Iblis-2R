// Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::New, as protoc wrote it in network_bgs_util_query_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "network_bgs_util_query_attempt.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BGSUtilQueryAttempt* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141DDCD58
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  attempt_duration_ms_ = GOOGLE_ULONGLONG(0);
  time_since_last_attempt_ms_ = GOOGLE_ULONGLONG(0);
  error_ = 0;
  bgs_error_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::BGSUtilQueryAttempt()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.BGSUtilQueryAttempt)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::SharedDtor() {
  if (this != BGSUtilQueryAttempt_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::~BGSUtilQueryAttempt() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.BGSUtilQueryAttempt)
  SharedDtor();
}

// 0x0000000140720420
Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt* Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::New() const {
  return new BGSUtilQueryAttempt;
}
