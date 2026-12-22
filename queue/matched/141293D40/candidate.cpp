// bgs::protocol::StringFieldRestriction::MergeFrom, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141293D40
#line 2960 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\global_extensions\\field_options.pb.cc"
void bgs::protocol::StringFieldRestriction::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const StringFieldRestriction* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const StringFieldRestriction*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
