// Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::~BGSUtilQueryAttempt, as protoc wrote it in network_bgs_util_query_attempt.pb.cc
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

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::SharedDtor() {
  if (this != BGSUtilQueryAttempt_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::~BGSUtilQueryAttempt() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.BGSUtilQueryAttempt)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::BGSUtilQueryAttempt() {}

// 0x0000000140720390 thunk vdtor:Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt
