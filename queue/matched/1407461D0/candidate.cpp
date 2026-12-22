// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::Clear, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

// client_changed_input_method.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_new_input_method()) {
      if (new_input_method_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        new_input_method_->clear();
      }
    }
    if (has_previous_input_method()) {
      if (previous_input_method_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        previous_input_method_->clear();
      }
    }
    previous_input_use_duration_ms_ = GOOGLE_ULONGLONG(0);
  }
  open_ui_panels_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001407461D0
void Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_input_method_usage()) {
      if (input_method_usage_ != NULL) input_method_usage_->::Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
