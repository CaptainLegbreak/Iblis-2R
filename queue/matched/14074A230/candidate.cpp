// Blizzard::Telemetry::Fenway::Client::AudioSettings::~AudioSettings, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AudioSettings* AudioSettings_default_instance_;   // 0x0000000141DDCE58
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::AudioSettings::SharedDtor() {
  if (language_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete language_;
  }
  if (this != AudioSettings_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::AudioSettings::~AudioSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::AudioSettings::AudioSettings() {}

// 0x000000014074A230 thunk vdtor:Blizzard::Telemetry::Fenway::Client::AudioSettings
