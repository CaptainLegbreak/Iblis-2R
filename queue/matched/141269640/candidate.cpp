// RepeatedPtrField<bgs::protocol::config::RPCMethodConfig>::Add, from google/protobuf/repeated_field.h
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace config { class RPCMethodConfig; }}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::config::RPCMethodConfig* RepeatedPtrField< ::bgs::protocol::config::RPCMethodConfig>::Add();   // 0x0000000141269640
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {

// 0x0000000141269640
template <> ::bgs::protocol::config::RPCMethodConfig* RepeatedPtrField< ::bgs::protocol::config::RPCMethodConfig>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
