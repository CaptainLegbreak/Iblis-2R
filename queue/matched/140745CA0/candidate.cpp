// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::MergeFrom, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140745CA0
#line 452 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_changed_input_method.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ChangedInputMethod_InputMethodUsage* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ChangedInputMethod_InputMethodUsage*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
