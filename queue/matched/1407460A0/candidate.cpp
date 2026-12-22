// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::~ChangedInputMethod, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChangedInputMethod* ChangedInputMethod_default_instance_;   // 0x0000000141DDCE38
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::SharedDtor() {
  if (this != ChangedInputMethod_default_instance_) {
    delete user_data_;
    delete input_method_usage_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::~ChangedInputMethod() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::ChangedInputMethod() {}

// 0x00000001407460A0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ChangedInputMethod
