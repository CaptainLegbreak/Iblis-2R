// Blizzard::Telemetry::Fenway::Client::ItemBought::MergeFrom, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_bought.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073AAC0
#line 462 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_bought.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemBought::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemBought* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemBought*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
