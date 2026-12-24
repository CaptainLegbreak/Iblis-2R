// Blizzard::Telemetry::Fenway::Client::GameContext::mutable_current_level, as protoc wrote it in common_game_context.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_GameContext_current_level
#include "common_game_context.pb.h"
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Level* Level_default_instance_;   // 0x0000000141DDCE10
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::Level::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = 0u;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::Level::Level()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.Level)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::Level::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != Level_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::Level::~Level() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.Level)
  SharedDtor();
}

// 0x000000014073E4E0
::Blizzard::Telemetry::Fenway::Client::Level* Blizzard::Telemetry::Fenway::Client::GameContext::mutable_current_level() {
  set_has_current_level();
  if (current_level_ == NULL) current_level_ = new ::Blizzard::Telemetry::Fenway::Client::Level;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameContext.current_level)
  return current_level_;
}
