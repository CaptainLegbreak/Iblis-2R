// bgs::protocol::TitleIconContentHandle::IsInitialized, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141228090
bool bgs::protocol::TitleIconContentHandle::IsInitialized() const {

  if (has_content_handle()) {
    if (!this->content_handle().IsInitialized()) return false;
  }
  return true;
}
