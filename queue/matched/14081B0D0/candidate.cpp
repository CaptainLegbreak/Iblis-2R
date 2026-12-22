// Blizzard::Telemetry::FieldOptions::Clear, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081B0D0
void Blizzard::Telemetry::FieldOptions::Clear() {
  if (_has_bits_[0 / 32] & 31) {
    if (has_mapped_type()) {
      if (mapped_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        mapped_type_->clear();
      }
    }
    if (has_elastic_analyzer()) {
      if (elastic_analyzer_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        elastic_analyzer_->clear();
      }
    }
    realtime_ = false;
    if (has_elastic_path_move()) {
      if (elastic_path_move_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        elastic_path_move_->clear();
      }
    }
    if (has_crm_field_name()) {
      if (crm_field_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        crm_field_name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
