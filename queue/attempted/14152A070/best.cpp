// out-of-line MessageSizeNoVirtual 0x1415281F0 is defined here as submitted, so the compiler knows the registers it
// leaves alone (MATCHING_LESSONS "A value kept in r8-r11 across a call").
// A protobuf 2.6.1 lite message's ByteSize, as protoc writes it (unknown fields kept as a string): two optional
// uint64 fields. VarintSize64 stays out of line (wire_format_ltcg.h), and LTCG knew it
// leaves r8/r9 alone, so the message and the has-bits stay there across the call.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1415281F0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline float field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline float field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline float field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline float field4() const { return field4_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    float field1_;   // 0x38
    float field2_;   // 0x3c
    float field3_;   // 0x40
    float field4_;   // 0x44
};

// inlined into MessageSizeNoVirtual (no out-of-line copy is known)
inline int Message_1415281F0::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional float field1 = 1;
    if (has_field1()) {
      total_size += 1 + 4;
    }

    // optional float field2 = 2;
    if (has_field2()) {
      total_size += 1 + 4;
    }

    // optional float field3 = 3;
    if (has_field3()) {
      total_size += 1 + 4;
    }

    // optional float field4 = 4;
    if (has_field4()) {
      total_size += 1 + 4;
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}


namespace {

// 0x00000001415281F0
__declspec(noinline) int MessageSizeNoVirtual_1415281F0(const Message_1415281F0& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1415281F0::ByteSize());
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {

template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_1415281F0>(const Message_1415281F0& value)
{
  return MessageSizeNoVirtual_1415281F0(value);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14152A070 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline float field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline float field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline float field10() const { return field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint32 field11() const { return field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field12() const { return field12_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::uint32 field13() const { return field13_; }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field14() const { return field14_; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field15() const { return field15_; }
    inline bool has_field16() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline float field16() const { return field16_; }
    inline bool has_field17() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline const Message_1415281F0& field17(const Object_14152A070* default_instance) const {
      return field17_ != NULL ? *field17_ : *default_instance->field17_;
    }
    inline bool has_field18() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline float field18() const { return field18_; }
    inline bool has_field19() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline float field19() const { return field19_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline const Message_1415281F0& field20(const Object_14152A070* default_instance) const {
      return field20_ != NULL ? *field20_ : *default_instance->field20_;
    }
    inline bool has_field21() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline const Message_1415281F0& field21(const Object_14152A070* default_instance) const {
      return field21_ != NULL ? *field21_ : *default_instance->field21_;
    }
    inline bool has_field22() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline const Message_1415281F0& field22(const Object_14152A070* default_instance) const {
      return field22_ != NULL ? *field22_ : *default_instance->field22_;
    }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Object_14152A070* default_instance_;   // 0x0000000141E113C0
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::uint64 field5_;   // 0x50
    ::google::protobuf::uint32 field4_;   // 0x58
    float field6_;   // 0x5c
    ::google::protobuf::uint64 field7_;   // 0x60
    ::google::protobuf::uint64 field8_;   // 0x68
    float field9_;   // 0x70
    float field10_;   // 0x74
    ::google::protobuf::uint32 field11_;   // 0x78
    ::google::protobuf::uint32 field12_;   // 0x7c
    ::google::protobuf::uint32 field13_;   // 0x80
    ::google::protobuf::uint32 field14_;   // 0x84
    ::google::protobuf::uint32 field15_;   // 0x88
    float field16_;   // 0x8c
    Message_1415281F0* field17_;   // 0x90
    float field18_;   // 0x98
    float field19_;   // 0x9c
    Message_1415281F0* field20_;   // 0xa0
    Message_1415281F0* field21_;   // 0xa8
    Message_1415281F0* field22_;   // 0xb0
};

// 0x000000014152A070
int Object_14152A070::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bytes field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field1());
    }

    // optional bytes field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field2());
    }

    // optional bytes field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field3());
    }

    // optional uint32 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field4());
    }

    // optional uint64 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field5());
    }

    // optional float field6 = 6;
    if (has_field6()) {
      total_size += 2 + 4;
    }

    // optional uint64 field7 = 7;
    if (has_field7()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field7());
    }

    // optional uint64 field8 = 8;
    if (has_field8()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field8());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional float field9 = 9;
    if (has_field9()) {
      total_size += 2 + 4;
    }

    // optional float field10 = 10;
    if (has_field10()) {
      total_size += 2 + 4;
    }

    // optional uint32 field11 = 11;
    if (has_field11()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field11());
    }

    // optional uint32 field12 = 12;
    if (has_field12()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field12());
    }

    // optional uint32 field13 = 13;
    if (has_field13()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field13());
    }

    // optional uint32 field14 = 14;
    if (has_field14()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field14());
    }

    // optional uint32 field15 = 15;
    if (has_field15()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field15());
    }

    // optional float field16 = 16;
    if (has_field16()) {
      total_size += 2 + 4;
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_14152A070* default_instance = default_instance_;
    // optional .Message_1415281F0 field17 = 17;
    if (has_field17()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field17(default_instance));
    }

    // optional float field18 = 18;
    if (has_field18()) {
      total_size += 2 + 4;
    }

    // optional float field19 = 19;
    if (has_field19()) {
      total_size += 2 + 4;
    }

    // optional .Message_1415281F0 field20 = 20;
    if (has_field20()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field20(default_instance));
    }

    // optional .Message_1415281F0 field21 = 21;
    if (has_field21()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field21(default_instance));
    }

    // optional .Message_1415281F0 field22 = 22;
    if (has_field22()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field22(default_instance));
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
