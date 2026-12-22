// bgs::protocol::resources::v1::GetTitleIconsRequest::Clear, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141224640
void bgs::protocol::resources::v1::GetTitleIconsRequest::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<GetTitleIconsRequest*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(usage_, version_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  title_ids_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
