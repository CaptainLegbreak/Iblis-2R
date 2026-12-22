// bgs::protocol::channel::v2::GetPublicChannelTypesOptions::MergeFrom, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A2210
#line 3606 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
void bgs::protocol::channel::v2::GetPublicChannelTypesOptions::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GetPublicChannelTypesOptions* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GetPublicChannelTypesOptions*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
