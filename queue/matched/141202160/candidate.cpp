// bgs::protocol::whisper::v1::AdvanceClearTimeNotification::MergeFrom, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141202160
#line 2067 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_listener.pb.cc"
void bgs::protocol::whisper::v1::AdvanceClearTimeNotification::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const AdvanceClearTimeNotification* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const AdvanceClearTimeNotification*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
