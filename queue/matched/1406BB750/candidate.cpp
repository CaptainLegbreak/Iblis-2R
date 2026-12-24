// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::mutable_cpu_details, as protoc wrote it in client_loading_screen_updated.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_LoadingScreenUpdated_cpu_details
#include "client_loading_screen_updated.pb.h"
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CpuDetails* CpuDetails_default_instance_;   // 0x0000000141CEDC60
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CpuDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  vendor_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  brand_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  frequency_ = GOOGLE_ULONGLONG(0);
  core_count_ = 0u;
  hardware_thread_count_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CpuDetails::CpuDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CpuDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CpuDetails::SharedDtor() {
  if (vendor_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete vendor_;
  }
  if (brand_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete brand_;
  }
  if (this != CpuDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CpuDetails::~CpuDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CpuDetails)
  SharedDtor();
}

// 0x00000001406BB750
::Blizzard::Telemetry::Fenway::Client::CpuDetails* Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::mutable_cpu_details() {
  set_has_cpu_details();
  if (cpu_details_ == NULL) cpu_details_ = new ::Blizzard::Telemetry::Fenway::Client::CpuDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated.cpu_details)
  return cpu_details_;
}
