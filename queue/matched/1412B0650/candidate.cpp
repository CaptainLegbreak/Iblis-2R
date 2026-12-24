// bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::MergePartialFromCodedStream, as protoc wrote it in block_list_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace block_list { namespace v1 { namespace client { class UnblockPlayerAssignment; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* RepeatedPtrField< ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>::Add();   // 0x00000001412B0900
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v1/block_list_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* value);   // 0x000000014071CA30

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412B0650
bool bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.block_list.v1.client.BlockedPlayerRemovedNotification)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 agent_account_id = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &agent_account_id_)));
          set_has_agent_account_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_player;
        break;
      }

      // repeated .bgs.protocol.block_list.v1.client.UnblockPlayerAssignment player = 2;
      case 2: {
        if (tag == 18) {
         parse_player:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_player()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_player;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.block_list.v1.client.BlockedPlayerRemovedNotification)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.block_list.v1.client.BlockedPlayerRemovedNotification)
  return false;
#undef DO_
}
