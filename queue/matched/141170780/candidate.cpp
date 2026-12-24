// bgs::protocol::account::v1::SubscriberReference::mutable_game_account_options, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_SubscriberReference_game_account_options
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::GameAccountFieldOptions::SharedCtor() {
  _cached_size_ = 0;
  all_fields_ = false;
  field_game_level_info_ = false;
  field_game_time_info_ = false;
  field_game_status_ = false;
  field_raf_info_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameAccountFieldOptions::GameAccountFieldOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameAccountFieldOptions)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountFieldOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountFieldOptions::~GameAccountFieldOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountFieldOptions)
  SharedDtor();
}

// 0x0000000141170780
::bgs::protocol::account::v1::GameAccountFieldOptions* bgs::protocol::account::v1::SubscriberReference::mutable_game_account_options() {
  set_has_game_account_options();
  if (game_account_options_ == NULL) game_account_options_ = new ::bgs::protocol::account::v1::GameAccountFieldOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.SubscriberReference.game_account_options)
  return game_account_options_;
}
