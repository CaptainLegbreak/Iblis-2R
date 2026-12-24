// out-of-line MessageSizeNoVirtual 0x141351350 is defined here as verified, so the compiler knows the registers it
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

class Message_141351350 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::uint32 field2_;   // 0x40
};

// inlined into MessageSizeNoVirtual (no out-of-line copy is known)
inline int Message_141351350::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bytes field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field1());
    }

    // optional uint32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field2());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace {

// 0x0000000141351350
__declspec(noinline) int MessageSizeNoVirtual_141351350(const Message_141351350& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141351350::ByteSize());
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {

template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_141351350>(const Message_141351350& value)
{
  return MessageSizeNoVirtual_141351350(value);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14134A110 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field8() const { return field8_; }
    inline int field9_size() const { return field9_.size(); }
    inline const Message_141351350& field9(int index) const { return field9_.Get(index); }
    inline int field10_size() const { return field10_.size(); }
    inline ::google::protobuf::uint32 field10(int index) const { return field10_.Get(index); }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field11() const { return field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field12() const { return field12_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field1_;   // 0x38
    ::google::protobuf::string* field3_;   // 0x40
    ::google::protobuf::uint32 field2_;   // 0x48
    ::google::protobuf::uint32 field4_;   // 0x4c
    ::google::protobuf::string* field6_;   // 0x50
    ::google::protobuf::uint32 field5_;   // 0x58
    ::google::protobuf::uint32 field7_;   // 0x5c
    ::google::protobuf::RepeatedPtrField< Message_141351350 > field9_;   // 0x60
    ::google::protobuf::uint32 field8_;   // 0x78
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field10_;   // 0x80
    ::google::protobuf::uint32 field12_;   // 0x90
    bool field11_;   // 0x94
};

// 0x000000014134A110
int Object_14134A110::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field1());
    }

    // optional uint32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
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

    // optional uint32 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field5());
    }

    // optional bytes field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field6());
    }

    // optional uint32 field7 = 7;
    if (has_field7()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field7());
    }

    // optional uint32 field8 = 8;
    if (has_field8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field8());
    }

  }
  if (_has_bits_[10 / 32] & (0xffu << (10 % 32))) {
    // optional bool field11 = 11;
    if (has_field11()) {
      total_size += 1 + 1;
    }

    // optional uint32 field12 = 12;
    if (has_field12()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field12());
    }

  }
  // repeated .Message_141351350 field9 = 9;
  total_size += 1 * this->field9_size();
  for (int i = 0; i < this->field9_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field9(i));
  }

  // repeated uint32 field10 = 10;
  {
    int data_size = 0;
    for (int i = 0; i < this->field10_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::
        UInt32Size(this->field10(i));
    }
    total_size += 1 * this->field10_size() + data_size;
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
