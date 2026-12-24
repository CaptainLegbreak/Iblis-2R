// bgs::protocol::channel::v2::ChannelMembershipState::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace channel { namespace v2 { class ChannelInvitation; }}}}
namespace google {
namespace protobuf {
template <> void RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelInvitation>::Clear();   // 0x00000001407245B0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A7C40
void bgs::protocol::channel::v2::ChannelMembershipState::Clear() {
  description_.Clear();
  invitation_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
