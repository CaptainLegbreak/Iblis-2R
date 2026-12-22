// Blizzard::Telemetry::Fenway::Client::InventoryState::MergeFrom, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075CC90
#line 989 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\common_inventory_state.pb.cc"
void Blizzard::Telemetry::Fenway::Client::InventoryState::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const InventoryState* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const InventoryState*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
