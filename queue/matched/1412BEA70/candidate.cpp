// bgs::protocol::SDKServiceOptions::MergePartialFromCodedStream, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/service_options.ltcg.h"

// 0x00000001412BEA70
bool bgs::protocol::SDKServiceOptions::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.SDKServiceOptions)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool inbound = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &inbound_)));
          set_has_inbound();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_outbound;
        break;
      }

      // optional bool outbound = 2;
      case 2: {
        if (tag == 16) {
         parse_outbound:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &outbound_)));
          set_has_outbound();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_use_client_id;
        break;
      }

      // optional bool use_client_id = 3;
      case 3: {
        if (tag == 24) {
         parse_use_client_id:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &use_client_id_)));
          set_has_use_client_id();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.SDKServiceOptions)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.SDKServiceOptions)
  return false;
#undef DO_
}
