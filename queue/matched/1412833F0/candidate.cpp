// bgs::protocol::profanity::v1::WordFilter::New, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace profanity {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static WordFilter* WordFilter_default_instance_;   // 0x0000000141E10340
}  // namespace v1
}  // namespace profanity
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::profanity::v1::WordFilter::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  regex_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::profanity::v1::WordFilter::WordFilter()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.profanity.v1.WordFilter)
}

IBLIS_SHDTOR void bgs::protocol::profanity::v1::WordFilter::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (regex_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete regex_;
  }
  if (this != WordFilter_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::profanity::v1::WordFilter::~WordFilter() {
  // @@protoc_insertion_point(destructor:bgs.protocol.profanity.v1.WordFilter)
  SharedDtor();
}

// 0x00000001412833F0
bgs::protocol::profanity::v1::WordFilter* bgs::protocol::profanity::v1::WordFilter::New() const {
  return new WordFilter;
}
