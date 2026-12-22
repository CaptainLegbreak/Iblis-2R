// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::~GameClientClosed_ClosingContext, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::GameClientClosed_ClosingContext() {}

// 0x00000001407146B0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext
