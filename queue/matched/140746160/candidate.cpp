// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::New, as protoc wrote it in client_changed_input_method.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  input_method_usage_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::ChangedInputMethod()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod)
}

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

// 0x0000000140746160
Blizzard::Telemetry::Fenway::Client::ChangedInputMethod* Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::New() const {
  return new ChangedInputMethod;
}
