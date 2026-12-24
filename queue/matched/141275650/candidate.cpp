// bgs::protocol::connection::v1::ConnectResponse::MergePartialFromCodedStream, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ConnectResponse_server_id
#define IBLIS_KEPT_ConnectResponse_client_id
#define IBLIS_KEPT_ConnectResponse_bind_response
#define IBLIS_KEPT_ConnectResponse_content_handle_array
#define IBLIS_KEPT_ConnectResponse_binary_content_handle_array
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ProcessId>(io::CodedInputStream* input_arg, ::bgs::protocol::ProcessId* value);   // 0x00000001411AC5C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::connection::v1::BindResponse>(io::CodedInputStream* input_arg, ::bgs::protocol::connection::v1::BindResponse* value);   // 0x0000000141279BC0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::connection::v1::ConnectionMeteringContentHandles>(io::CodedInputStream* input_arg, ::bgs::protocol::connection::v1::ConnectionMeteringContentHandles* value);   // 0x0000000141279DB0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141275650
bool bgs::protocol::connection::v1::ConnectResponse::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.connection.v1.ConnectResponse)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // required .bgs.protocol.ProcessId server_id = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_server_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_client_id;
        break;
      }

      // optional .bgs.protocol.ProcessId client_id = 2;
      case 2: {
        if (tag == 18) {
         parse_client_id:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_client_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_bind_result;
        break;
      }

      // optional uint32 bind_result = 3;
      case 3: {
        if (tag == 24) {
         parse_bind_result:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &bind_result_)));
          set_has_bind_result();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_bind_response;
        break;
      }

      // optional .bgs.protocol.connection.v1.BindResponse bind_response = 4;
      case 4: {
        if (tag == 34) {
         parse_bind_response:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_bind_response()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_content_handle_array;
        break;
      }

      // optional .bgs.protocol.connection.v1.ConnectionMeteringContentHandles content_handle_array = 5;
      case 5: {
        if (tag == 42) {
         parse_content_handle_array:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_content_handle_array()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_server_time;
        break;
      }

      // optional uint64 server_time = 6;
      case 6: {
        if (tag == 48) {
         parse_server_time:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &server_time_)));
          set_has_server_time();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_use_bindless_rpc;
        break;
      }

      // optional bool use_bindless_rpc = 7 [default = false];
      case 7: {
        if (tag == 56) {
         parse_use_bindless_rpc:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &use_bindless_rpc_)));
          set_has_use_bindless_rpc();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_binary_content_handle_array;
        break;
      }

      // optional .bgs.protocol.connection.v1.ConnectionMeteringContentHandles binary_content_handle_array = 8;
      case 8: {
        if (tag == 66) {
         parse_binary_content_handle_array:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_binary_content_handle_array()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_ciid;
        break;
      }

      // optional string ciid = 9;
      case 9: {
        if (tag == 74) {
         parse_ciid:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_ciid()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->ciid(), ::google::protobuf::internal::WireFormat::PARSE, "ciid"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_connected_region;
        break;
      }

      // optional uint32 connected_region = 10;
      case 10: {
        if (tag == 80) {
         parse_connected_region:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &connected_region_)));
          set_has_connected_region();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.connection.v1.ConnectResponse)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.connection.v1.ConnectResponse)
  return false;
#undef DO_
}
