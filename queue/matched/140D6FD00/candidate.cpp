// Blizzard::Telemetry::Fenway::Client::ItemIdentified::MergeFrom, as protoc wrote it in item_identified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_identified.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D6FD00
#line 378 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_identified.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemIdentified::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemIdentified* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemIdentified*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
