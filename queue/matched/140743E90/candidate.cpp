// Blizzard::Telemetry::Fenway::Client::MouseClick::New, as protoc wrote it in client_mouse_click.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::MouseClick::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  mouse_x_ = 0;
  mouse_y_ = 0;
  mouse_button_ = 0;
  screen_width_ = 0;
  screen_height_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::MouseClick::MouseClick()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.MouseClick)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::MouseClick::SharedDtor() {
  if (this != MouseClick_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::MouseClick::~MouseClick() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.MouseClick)
  SharedDtor();
}

// 0x0000000140743E90
Blizzard::Telemetry::Fenway::Client::MouseClick* Blizzard::Telemetry::Fenway::Client::MouseClick::New() const {
  return new MouseClick;
}
