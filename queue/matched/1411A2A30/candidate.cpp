// bgs::protocol::channel::v2::FindChannelOptions::SerializeWithCachedSizes, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A2A30
void bgs::protocol::channel::v2::FindChannelOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.FindChannelOptions)
  // optional .bgs.protocol.channel.v2.UniqueChannelType type = 1;
  if (has_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->type(), output);
  }

  // optional string identity = 2;
  if (has_identity()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->identity(), output);
  }

  // optional fixed32 locale = 3;
  if (has_locale()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(3, this->locale(), output);
  }

  // repeated .bgs.protocol.v2.Attribute search_attribute = 4;
  for (int i = 0; i < this->search_attribute_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->search_attribute(i), output);
  }

  // repeated .bgs.protocol.account.v1.AccountId reservation = 6;
  for (int i = 0; i < this->reservation_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->reservation(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.FindChannelOptions)
}
