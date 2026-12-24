// bgs::protocol::block_list::v1::client::BlockListState::MergePartialFromCodedStream, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace block_list { namespace v1 { namespace client { class BlockedPlayer; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::block_list::v1::client::BlockedPlayer* RepeatedPtrField< ::bgs::protocol::block_list::v1::client::BlockedPlayer>::Add();   // 0x000000014122B370
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(io::CodedInputStream* input_arg, ::bgs::protocol::block_list::v1::client::BlockedPlayer* value);   // 0x000000014122B020

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014122ACC0
bool bgs::protocol::block_list::v1::client::BlockListState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.block_list.v1.client.BlockListState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.block_list.v1.client.BlockedPlayer player = 1;
      case 1: {
        if (tag == 10) {
         parse_player:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_player()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_player;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.block_list.v1.client.BlockListState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.block_list.v1.client.BlockListState)
  return false;
#undef DO_
}
