// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::MergeFrom, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407374D0
#line 418 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_transmogrified.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemTransmogrified* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemTransmogrified*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
