// bgs::protocol::connection::v1::ConnectResponse::IsInitialized, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412764C0
bool bgs::protocol::connection::v1::ConnectResponse::IsInitialized() const {
  if ((_has_bits_[0] & 0x00000001) != 0x00000001) return false;

  if (has_server_id()) {
    if (!this->server_id().IsInitialized()) return false;
  }
  if (has_client_id()) {
    if (!this->client_id().IsInitialized()) return false;
  }
  if (has_content_handle_array()) {
    if (!this->content_handle_array().IsInitialized()) return false;
  }
  if (has_binary_content_handle_array()) {
    if (!this->binary_content_handle_array().IsInitialized()) return false;
  }
  return true;
}
