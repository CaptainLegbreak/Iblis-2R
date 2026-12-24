// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::MergePartialFromCodedStream, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_PerformanceDecreaseUpdate_game_context
#define IBLIS_KEPT_PerformanceDecreaseUpdate_cpu_details
#define IBLIS_KEPT_PerformanceDecreaseUpdate_gpu_details
#define IBLIS_KEPT_PerformanceDecreaseUpdate_memory_details
#define IBLIS_KEPT_PerformanceDecreaseUpdate_graphics_settings
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CpuDetails* value);   // 0x0000000140716E00
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GpuDetails* value);   // 0x0000000140716F20
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::MemoryDetails* value);   // 0x0000000140717040
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings* value);   // 0x0000000140717910

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000140D7B660
bool Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_context()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_cpu_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 2;
      case 2: {
        if (tag == 18) {
         parse_cpu_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_cpu_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_gpu_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 3;
      case 3: {
        if (tag == 26) {
         parse_gpu_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_gpu_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_memory_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 4;
      case 4: {
        if (tag == 34) {
         parse_memory_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_memory_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_graphics_settings;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 5;
      case 5: {
        if (tag == 42) {
         parse_graphics_settings:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_graphics_settings()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_recovered;
        break;
      }

      // optional bool recovered = 6;
      case 6: {
        if (tag == 48) {
         parse_recovered:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &recovered_)));
          set_has_recovered();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_window_minimized;
        break;
      }

      // optional bool window_minimized = 7;
      case 7: {
        if (tag == 56) {
         parse_window_minimized:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &window_minimized_)));
          set_has_window_minimized();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_window_focus_dropped;
        break;
      }

      // optional bool window_focus_dropped = 8;
      case 8: {
        if (tag == 64) {
         parse_window_focus_dropped:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &window_focus_dropped_)));
          set_has_window_focus_dropped();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_hitch_duration_ms;
        break;
      }

      // optional uint64 hitch_duration_ms = 9;
      case 9: {
        if (tag == 72) {
         parse_hitch_duration_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &hitch_duration_ms_)));
          set_has_hitch_duration_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(85)) goto parse_frame_rate_min;
        break;
      }

      // optional float frame_rate_min = 10;
      case 10: {
        if (tag == 85) {
         parse_frame_rate_min:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &frame_rate_min_)));
          set_has_frame_rate_min();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(93)) goto parse_frame_rate_max;
        break;
      }

      // optional float frame_rate_max = 11;
      case 11: {
        if (tag == 93) {
         parse_frame_rate_max:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &frame_rate_max_)));
          set_has_frame_rate_max();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(101)) goto parse_frame_rate_avg;
        break;
      }

      // optional float frame_rate_avg = 12;
      case 12: {
        if (tag == 101) {
         parse_frame_rate_avg:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &frame_rate_avg_)));
          set_has_frame_rate_avg();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(109)) goto parse_cpu_time_min;
        break;
      }

      // optional float cpu_time_min = 13;
      case 13: {
        if (tag == 109) {
         parse_cpu_time_min:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &cpu_time_min_)));
          set_has_cpu_time_min();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(117)) goto parse_cpu_time_max;
        break;
      }

      // optional float cpu_time_max = 14;
      case 14: {
        if (tag == 117) {
         parse_cpu_time_max:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &cpu_time_max_)));
          set_has_cpu_time_max();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(125)) goto parse_cpu_time_avg;
        break;
      }

      // optional float cpu_time_avg = 15;
      case 15: {
        if (tag == 125) {
         parse_cpu_time_avg:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &cpu_time_avg_)));
          set_has_cpu_time_avg();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(133)) goto parse_gpu_time_min;
        break;
      }

      // optional float gpu_time_min = 16;
      case 16: {
        if (tag == 133) {
         parse_gpu_time_min:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &gpu_time_min_)));
          set_has_gpu_time_min();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(141)) goto parse_gpu_time_max;
        break;
      }

      // optional float gpu_time_max = 17;
      case 17: {
        if (tag == 141) {
         parse_gpu_time_max:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &gpu_time_max_)));
          set_has_gpu_time_max();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(149)) goto parse_gpu_time_avg;
        break;
      }

      // optional float gpu_time_avg = 18;
      case 18: {
        if (tag == 149) {
         parse_gpu_time_avg:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &gpu_time_avg_)));
          set_has_gpu_time_avg();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_vram_avg_used;
        break;
      }

      // optional uint64 vram_avg_used = 19;
      case 19: {
        if (tag == 152) {
         parse_vram_avg_used:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &vram_avg_used_)));
          set_has_vram_avg_used();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(160)) goto parse_vram_min_used;
        break;
      }

      // optional uint64 vram_min_used = 20;
      case 20: {
        if (tag == 160) {
         parse_vram_min_used:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &vram_min_used_)));
          set_has_vram_min_used();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(168)) goto parse_vram_max_used;
        break;
      }

      // optional uint64 vram_max_used = 21;
      case 21: {
        if (tag == 168) {
         parse_vram_max_used:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &vram_max_used_)));
          set_has_vram_max_used();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(176)) goto parse_vram_budget;
        break;
      }

      // optional uint64 vram_budget = 22;
      case 22: {
        if (tag == 176) {
         parse_vram_budget:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &vram_budget_)));
          set_has_vram_budget();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(184)) goto parse_vram_total;
        break;
      }

      // optional uint64 vram_total = 23;
      case 23: {
        if (tag == 184) {
         parse_vram_total:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &vram_total_)));
          set_has_vram_total();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(192)) goto parse_monsters_min_count;
        break;
      }

      // optional uint32 monsters_min_count = 24;
      case 24: {
        if (tag == 192) {
         parse_monsters_min_count:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &monsters_min_count_)));
          set_has_monsters_min_count();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(200)) goto parse_monsters_max_count;
        break;
      }

      // optional uint32 monsters_max_count = 25;
      case 25: {
        if (tag == 200) {
         parse_monsters_max_count:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &monsters_max_count_)));
          set_has_monsters_max_count();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(213)) goto parse_monsters_avg_count;
        break;
      }

      // optional float monsters_avg_count = 26;
      case 26: {
        if (tag == 213) {
         parse_monsters_avg_count:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &monsters_avg_count_)));
          set_has_monsters_avg_count();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
  return false;
#undef DO_
}
