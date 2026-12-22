// bgs::protocol::channel::v1::ListChannelsOptions::SerializeWithCachedSizes, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412993D0
void bgs::protocol::channel::v1::ListChannelsOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v1.ListChannelsOptions)
  // optional uint32 start_index = 1 [default = 0];
  if (has_start_index()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->start_index(), output);
  }

  // optional uint32 max_results = 2 [default = 16];
  if (has_max_results()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->max_results(), output);
  }

  // optional string name = 3;
  if (has_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->name(), output);
  }

  // optional fixed32 program = 4;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(4, this->program(), output);
  }

  // optional fixed32 locale = 5;
  if (has_locale()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(5, this->locale(), output);
  }

  // optional uint32 capacity_full = 6;
  if (has_capacity_full()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(6, this->capacity_full(), output);
  }

  // required .bgs.protocol.AttributeFilter attribute_filter = 7;
  if (has_attribute_filter()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->attribute_filter(), output);
  }

  // optional string channel_type = 8;
  if (has_channel_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->channel_type(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v1.ListChannelsOptions)
}
