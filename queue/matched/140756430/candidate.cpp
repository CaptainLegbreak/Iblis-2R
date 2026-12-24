// Blizzard::Telemetry::Fenway::Client::GpuDetails::New, as protoc wrote it in settings_system_gpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GpuDetails* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GpuDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  vendor_id_ = 0u;
  device_id_ = 0u;
  device_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  driver_version_ = GOOGLE_ULONGLONG(0);
  video_memory_size_gb_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GpuDetails::GpuDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GpuDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GpuDetails::SharedDtor() {
  if (device_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete device_name_;
  }
  if (this != GpuDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GpuDetails::~GpuDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GpuDetails)
  SharedDtor();
}

// 0x0000000140756430
Blizzard::Telemetry::Fenway::Client::GpuDetails* Blizzard::Telemetry::Fenway::Client::GpuDetails::New() const {
  return new GpuDetails;
}
