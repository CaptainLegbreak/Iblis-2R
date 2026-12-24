// bgs::protocol::EmbedInfo::New, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static EmbedInfo* EmbedInfo_default_instance_;   // 0x0000000141E104A0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::EmbedInfo::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  title_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  original_url_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  thumbnail_ = NULL;
  provider_ = NULL;
  description_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  html_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EmbedInfo::EmbedInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EmbedInfo)
}

IBLIS_SHDTOR void bgs::protocol::EmbedInfo::SharedDtor() {
  if (title_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete title_;
  }
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (original_url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete original_url_;
  }
  if (description_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete description_;
  }
  if (this != EmbedInfo_default_instance_) {
    delete thumbnail_;
    delete provider_;
    delete html_;
  }
}

IBLIS_DTOR bgs::protocol::EmbedInfo::~EmbedInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EmbedInfo)
  SharedDtor();
}

// 0x00000001412AA170
bgs::protocol::EmbedInfo* bgs::protocol::EmbedInfo::New() const {
  return new EmbedInfo;
}
