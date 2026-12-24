// bgs::protocol::BGSMethodOptions::SharedDtor, as protoc wrote it in method_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/method_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014123ACA0
void bgs::protocol::BGSMethodOptions::SharedDtor() {
  if (legacy_fanout_replacement_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete legacy_fanout_replacement_;
  }
  if (forward_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete forward_key_;
  }
  if (custom_region_resolver_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete custom_region_resolver_;
  }
  if (forward_key_proto_file_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete forward_key_proto_file_;
  }
  if (forward_shard_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete forward_shard_name_;
  }
  if (this != default_instance_) {
  }
}
