// bgs::protocol::session::v2::client::SessionVariables::MergePartialFromCodedStream, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/session_types.ltcg.h"

// 0x0000000141281E20
bool bgs::protocol::session::v2::client::SessionVariables::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.session.v2.client.SessionVariables)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 creation_timeout_s = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &creation_timeout_s_)));
          set_has_creation_timeout_s();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_recommended_mark_alive_interval_s;
        break;
      }

      // optional uint32 recommended_mark_alive_interval_s = 2;
      case 2: {
        if (tag == 16) {
         parse_recommended_mark_alive_interval_s:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &recommended_mark_alive_interval_s_)));
          set_has_recommended_mark_alive_interval_s();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_max_mark_alive_interval_s;
        break;
      }

      // optional uint32 max_mark_alive_interval_s = 3;
      case 3: {
        if (tag == 24) {
         parse_max_mark_alive_interval_s:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &max_mark_alive_interval_s_)));
          set_has_max_mark_alive_interval_s();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.session.v2.client.SessionVariables)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.session.v2.client.SessionVariables)
  return false;
#undef DO_
}
