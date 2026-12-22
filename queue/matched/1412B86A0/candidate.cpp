// bgs::protocol::recent_players::v1::client::RecentPlayersAddedNotification::MergeFrom, as protoc wrote it in recent_players_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412B86A0
#line 362 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v1\\recent_players_listener.pb.cc"
void bgs::protocol::recent_players::v1::client::RecentPlayersAddedNotification::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const RecentPlayersAddedNotification* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const RecentPlayersAddedNotification*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
