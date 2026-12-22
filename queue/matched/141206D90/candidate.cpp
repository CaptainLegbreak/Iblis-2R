// bgs::protocol::leaderboard::v1::client::Rank::~Rank, as protoc wrote it in leaderboard_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::Rank::SharedDtor() {
  if (leaderboard_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete leaderboard_id_;
  }
  if (entity_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete entity_id_;
  }
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (payload_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete payload_;
  }
  if (this != default_instance_) {
    delete user_;
    delete score_;
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::Rank::~Rank() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.Rank)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::leaderboard::v1::client::Rank::Rank() {}

// 0x0000000141206D90 thunk vdtor:bgs::protocol::leaderboard::v1::client::Rank
