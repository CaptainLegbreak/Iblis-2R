// bgs::protocol::channel::ChannelRoleSet::SerializeWithCachedSizes, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141239190
void bgs::protocol::channel::ChannelRoleSet::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.ChannelRoleSet)
  // repeated .bgs.protocol.channel.ChannelRole role = 1;
  for (int i = 0; i < this->role_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->role(i), output);
  }

  // repeated uint32 default_role = 2 [packed = true];
  if (this->default_role_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(2, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_default_role_cached_byte_size_);
  }
  for (int i = 0; i < this->default_role_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->default_role(i), output);
  }

  // optional string name = 3;
  if (has_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->name(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.ChannelRoleSet)
}
