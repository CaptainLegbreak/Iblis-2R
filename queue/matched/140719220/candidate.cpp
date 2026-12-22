// Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::~D2RServicesLoginAttempt, as protoc wrote it in network_d2rservices_login_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "network_d2rservices_login_attempt.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static D2RServicesLoginAttempt* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141DDCD28
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::SharedDtor() {
  if (this != D2RServicesLoginAttempt_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::~D2RServicesLoginAttempt() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.D2RServicesLoginAttempt)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::D2RServicesLoginAttempt() {}

// 0x0000000140719220 thunk vdtor:Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt
