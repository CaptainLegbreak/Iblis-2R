// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::New, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameClientClosed_ClosingContext* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141DDCD20
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  closed_at_ = GOOGLE_ULONGLONG(0);
  duration_open_ms_ = GOOGLE_ULONGLONG(0);
  location_closed_from_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::GameClientClosed_ClosingContext()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::SharedDtor() {
  if (location_closed_from_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete location_closed_from_;
  }
  if (this != GameClientClosed_ClosingContext_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::~GameClientClosed_ClosingContext() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  SharedDtor();
}

// 0x00000001407147A0
Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext* Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::New() const {
  return new GameClientClosed_ClosingContext;
}
