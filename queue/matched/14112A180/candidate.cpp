// RepeatedPtrField<bgs::protocol::channel::v2::ChannelDescription>::Add, from google/protobuf/repeated_field.h
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace channel { namespace v2 { class ChannelDescription; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v2::ChannelDescription* RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelDescription>::Add();   // 0x000000014112A180
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {

// 0x000000014112A180
template <> ::bgs::protocol::channel::v2::ChannelDescription* RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelDescription>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
