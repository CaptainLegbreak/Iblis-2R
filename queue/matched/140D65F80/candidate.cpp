// Blizzard::Telemetry::Fenway::Client::ItemImbued::MergeFrom, as protoc wrote it in item_imbued.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_imbued.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D65F80
#line 377 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_imbued.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemImbued::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemImbued* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemImbued*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
