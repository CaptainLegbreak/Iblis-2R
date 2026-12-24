// RepeatedPtrField<bgs::protocol::TitleIconContentHandle>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { class TitleIconContentHandle; }}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::TitleIconContentHandle* RepeatedPtrField< ::bgs::protocol::TitleIconContentHandle>::Add();   // 0x00000001411A0DD0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static TitleIconContentHandle* TitleIconContentHandle_default_instance_;   // 0x0000000141D20D88
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::TitleIconContentHandle::SharedCtor() {
  _cached_size_ = 0;
  title_id_ = 0u;
  content_handle_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::TitleIconContentHandle::TitleIconContentHandle()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.TitleIconContentHandle)
}

IBLIS_SHDTOR void bgs::protocol::TitleIconContentHandle::SharedDtor() {
  if (this != TitleIconContentHandle_default_instance_) {
    delete content_handle_;
  }
}

IBLIS_DTOR bgs::protocol::TitleIconContentHandle::~TitleIconContentHandle() {
  // @@protoc_insertion_point(destructor:bgs.protocol.TitleIconContentHandle)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411A0DD0
template <> ::bgs::protocol::TitleIconContentHandle* RepeatedPtrField< ::bgs::protocol::TitleIconContentHandle>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
