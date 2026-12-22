// Blizzard::Telemetry::Fenway::Client::ItemSold::MergeFrom, as protoc wrote it in item_sold.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_sold.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073CD20
#line 414 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_sold.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemSold::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemSold* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemSold*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
