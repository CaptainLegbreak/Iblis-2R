// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it, with its sub-message's size inlined.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14118E530 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14118E530::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
      total_size += 1 + 4;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_14118E530>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014118E530
__declspec(noinline) int MessageSize_14118E530(const Message_14118E530& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14118E530::ByteSize());
}

}  // namespace

class Helper_0000000140C60AA0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x20 - 0x18];
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline int Helper_0000000140C60AA0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit1()) {
      total_size += 1 + 4;
    }

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace {

// WireFormatLite::MessageSizeNoVirtual<Helper_0000000140C60AA0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014118E1C0
__declspec(noinline) int MessageSize_14118E1C0(const Helper_0000000140C60AA0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Helper_0000000140C60AA0::ByteSize());
}

}  // namespace

class Message_141253910_Field1 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E530& field1(const Message_141253910_Field1* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Helper_0000000140C60AA0& field2(const Message_141253910_Field1* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141253910_Field1* default_instance_;   // 0x0000000141E10150
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E530* field1_;
    Helper_0000000140C60AA0* field2_;
};

__forceinline int Message_141253910_Field1::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Message_141253910_Field1* default_instance = default_instance_;
    // optional .Message_14118E530 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        MessageSize_14118E530(this->field1(default_instance));
    }

    // optional .Helper_0000000140C60AA0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        MessageSize_14118E1C0(this->field2(default_instance));
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_141253910 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141253910_Field1& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141253910* default_instance_;   // 0x0000000141E10158
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141253910_Field1* field1_;
    ::google::protobuf::string* field2_;
};

// 0x0000000141253910
int Message_141253910::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141253910_Field1 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional string field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field2());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
