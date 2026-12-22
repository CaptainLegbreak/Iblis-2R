// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::New, as protoc wrote it in item_trade_completed.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  current_player_gold_offer_ = GOOGLE_ULONGLONG(0);
  other_player_gold_offer_ = GOOGLE_ULONGLONG(0);
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::TradeTransactionCompleted()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
}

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

// 0x0000000140D7DDD0
Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted* Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::New() const {
  return new TradeTransactionCompleted;
}
