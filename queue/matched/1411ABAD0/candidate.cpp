// bgs::protocol::channel::v2::Suggestion::MergePartialFromCodedStream, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.ltcg.h"

// 0x00000001411ABAD0
bool bgs::protocol::channel::v2::Suggestion::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.channel.v2.Suggestion)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.channel.v2.ChannelId channel_id = 2;
      case 2: {
        if (tag == 18) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_channel_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_suggester;
        break;
      }

      // optional .bgs.protocol.channel.v2.MemberDescription suggester = 3;
      case 3: {
        if (tag == 26) {
         parse_suggester:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_suggester()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_suggestee;
        break;
      }

      // optional .bgs.protocol.channel.v2.MemberDescription suggestee = 4;
      case 4: {
        if (tag == 34) {
         parse_suggestee:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_suggestee()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_creation_time;
        break;
      }

      // optional uint64 creation_time = 7;
      case 7: {
        if (tag == 56) {
         parse_creation_time:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &creation_time_)));
          set_has_creation_time();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:bgs.protocol.channel.v2.Suggestion)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.channel.v2.Suggestion)
  return false;
#undef DO_
}
