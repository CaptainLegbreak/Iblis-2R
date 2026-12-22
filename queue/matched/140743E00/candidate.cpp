// Blizzard::Telemetry::Fenway::Client::MouseClick::~MouseClick, as protoc wrote it in client_mouse_click.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_mouse_click.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MouseClick* MouseClick_default_instance_;   // 0x0000000141DDCE30
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::MouseClick::SharedDtor() {
  if (this != MouseClick_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::MouseClick::~MouseClick() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.MouseClick)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::MouseClick::MouseClick() {}

// 0x0000000140743E00 thunk vdtor:Blizzard::Telemetry::Fenway::Client::MouseClick
