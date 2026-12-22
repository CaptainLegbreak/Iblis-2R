// bgs::protocol::channel::v2::PublicChannelState::SerializeWithCachedSizes, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A4AD0
void bgs::protocol::channel::v2::PublicChannelState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.PublicChannelState)
  // optional string identity = 1;
  if (has_identity()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->identity(), output);
  }

  // optional fixed32 locale = 2;
  if (has_locale()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(2, this->locale(), output);
  }

  // repeated .bgs.protocol.v2.Attribute search_attribute = 3;
  for (int i = 0; i < this->search_attribute_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->search_attribute(i), output);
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
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.PublicChannelState)
}
