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

class Message_1414869D0 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x00000001414869D0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_1414869D0>(const Message_1414869D0& value) {
  return LengthDelimitedSize(value.Message_1414869D0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141484640 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x0000000141484640
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_141484640>(const Message_141484640& value) {
  return LengthDelimitedSize(value.Message_141484640::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1413365B0 : public ::google::protobuf::MessageLite
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1413365B0>(const Message_1413365B0& value);   // 0x00000001413365B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141487BA0 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x0000000141487BA0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_141487BA0>(const Message_141487BA0& value) {
  return LengthDelimitedSize(value.Message_141487BA0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14148A8D0 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x000000014148A8D0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_14148A8D0>(const Message_14148A8D0& value) {
  return LengthDelimitedSize(value.Message_14148A8D0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141517C30Child14 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
};

// inlined into its caller (no out-of-line copy is known)
inline int Message_141517C30Child14::ByteSize() const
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

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Object_1414895F0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1414869D0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_141484640& field4(const Object_1414895F0* default_instance) const {
      return field4_ != NULL ? *field4_ : *default_instance->field4_;
    }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1413365B0& field5(const Object_1414895F0* default_instance) const {
      return field5_ != NULL ? *field5_ : *default_instance->field5_;
    }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const Message_141487BA0& field11(const Object_1414895F0* default_instance) const {
      return field11_ != NULL ? *field11_ : *default_instance->field11_;
    }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const Message_141487BA0& field12(const Object_1414895F0* default_instance) const {
      return field12_ != NULL ? *field12_ : *default_instance->field12_;
    }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const Message_14148A8D0& field13(const Object_1414895F0* default_instance) const {
      return field13_ != NULL ? *field13_ : *default_instance->field13_;
    }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const Message_141517C30Child14& field14(const Object_1414895F0* default_instance) const {
      return field14_ != NULL ? *field14_ : *default_instance->field14_;
    }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Object_1414895F0* default_instance_;   // 0x0000000141D22130
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1414869D0* field1_;   // 0x38
    ::google::protobuf::uint64 field2_;   // 0x40
    ::google::protobuf::uint64 field3_;   // 0x48
    Message_141484640* field4_;   // 0x50
    Message_1413365B0* field5_;   // 0x58
    ::google::protobuf::string* field6_;   // 0x60
    ::google::protobuf::uint64 field8_;   // 0x68
    ::google::protobuf::uint64 field9_;   // 0x70
    ::google::protobuf::string* field10_;   // 0x78
    Message_141487BA0* field11_;   // 0x80
    Message_141487BA0* field12_;   // 0x88
    Message_14148A8D0* field13_;   // 0x90
    Message_141517C30Child14* field14_;   // 0x98
    ::google::protobuf::uint32 field7_;   // 0xa0
};

// 0x00000001414895F0
int Object_1414895F0::ByteSize() const
{
  int total_size = 0;

  // read once for the function, as the image does (LTCG)
  const Object_1414895F0* default_instance = default_instance_;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1414869D0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional uint64 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field2());
    }

    // optional uint64 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field3());
    }

    // optional .Message_141484640 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field4(default_instance));
    }

    // optional .Message_1413365B0 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field5(default_instance));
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

    // optional uint64 field8 = 8;
    if (has_field8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field8());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint64 field9 = 9;
    if (has_field9()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field9());
    }

    // optional bytes field10 = 10;
    if (has_field10()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field10());
    }

    // optional .Message_141487BA0 field11 = 11;
    if (has_field11()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field11(default_instance));
    }

    // optional .Message_141487BA0 field12 = 12;
    if (has_field12()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field12(default_instance));
    }

    // optional .Message_14148A8D0 field13 = 13;
    if (has_field13()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field13(default_instance));
    }

    // optional .Message_141517C30Child14 field14 = 14;
    if (has_field14()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field14(default_instance));
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
