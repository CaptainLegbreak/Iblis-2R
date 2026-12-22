// Blizzard::Telemetry::Fenway::Client::ItemSocketed::MergeFrom, as protoc wrote it in item_socketed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_socketed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D70C60
#line 377 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_socketed.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemSocketed::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemSocketed* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemSocketed*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
