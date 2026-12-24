// bgs::protocol::EmbedInfo::mutable_thumbnail, as protoc wrote it in embed_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_EmbedInfo_thumbnail
#include "bgs/low/pb/client/embed_types.pb.h"
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static EmbedImage* EmbedImage_default_instance_;   // 0x0000000141E104B0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::EmbedImage::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  url_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  width_ = 0u;
  height_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EmbedImage::EmbedImage()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EmbedImage)
}

IBLIS_SHDTOR void bgs::protocol::EmbedImage::SharedDtor() {
  if (url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete url_;
  }
  if (this != EmbedImage_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EmbedImage::~EmbedImage() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EmbedImage)
  SharedDtor();
}

// 0x00000001412A7D90
::bgs::protocol::EmbedImage* bgs::protocol::EmbedInfo::mutable_thumbnail() {
  set_has_thumbnail();
  if (thumbnail_ == NULL) thumbnail_ = new ::bgs::protocol::EmbedImage;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.EmbedInfo.thumbnail)
  return thumbnail_;
}
