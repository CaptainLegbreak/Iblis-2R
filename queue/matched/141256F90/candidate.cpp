// bgs::protocol::GetEventOptions::SerializeWithCachedSizes, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141256F90
void bgs::protocol::GetEventOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.GetEventOptions)
  // optional uint64 fetch_from = 1;
  if (has_fetch_from()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->fetch_from(), output);
  }

  // optional uint64 fetch_until = 2;
  if (has_fetch_until()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->fetch_until(), output);
  }

  // optional uint32 max_events = 3;
  if (has_max_events()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->max_events(), output);
  }

  // optional .bgs.protocol.EventOrder order = 4;
  if (has_order()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      4, this->order(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.GetEventOptions)
}
