// bgs::protocol::EmbedInfo::mutable_html, as protoc wrote it in embed_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_EmbedInfo_html
#include "bgs/low/pb/client/embed_types.pb.h"
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static EmbedHTML* EmbedHTML_default_instance_;   // 0x0000000141E104B8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::EmbedHTML::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  content_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  width_ = 0u;
  height_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EmbedHTML::EmbedHTML()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EmbedHTML)
}

IBLIS_SHDTOR void bgs::protocol::EmbedHTML::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != EmbedHTML_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EmbedHTML::~EmbedHTML() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EmbedHTML)
  SharedDtor();
}

// 0x00000001412A7F00
::bgs::protocol::EmbedHTML* bgs::protocol::EmbedInfo::mutable_html() {
  set_has_html();
  if (html_ == NULL) html_ = new ::bgs::protocol::EmbedHTML;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.EmbedInfo.html)
  return html_;
}
