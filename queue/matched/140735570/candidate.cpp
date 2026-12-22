// Blizzard::Telemetry::Fenway::Client::ItemDetails::MergeFrom, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140735570
#line 1307 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\common_item_detailed_state.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ItemDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ItemDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ItemDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
