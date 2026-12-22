// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::~TradeTransactionCompleted, as protoc wrote it in item_trade_completed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static TradeTransactionCompleted* TradeTransactionCompleted_default_instance_;   // 0x0000000141DEB900
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::SharedDtor() {
  if (this != TradeTransactionCompleted_default_instance_) {
    delete user_data_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::~TradeTransactionCompleted() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::TradeTransactionCompleted() {}

// 0x0000000140D7DD10 thunk vdtor:Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted
