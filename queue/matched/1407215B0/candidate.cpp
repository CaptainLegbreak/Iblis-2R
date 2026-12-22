// Blizzard::Telemetry::Fenway::Client::BGSDisconnect::~BGSDisconnect, as protoc wrote it in network_bgs_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "network_bgs_disconnect.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BGSDisconnect* BGSDisconnect_default_instance_;   // 0x0000000141DDCD60
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::BGSDisconnect::SharedDtor() {
  if (this != BGSDisconnect_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::BGSDisconnect::~BGSDisconnect() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.BGSDisconnect)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::BGSDisconnect::BGSDisconnect() {}

// 0x00000001407215B0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::BGSDisconnect
