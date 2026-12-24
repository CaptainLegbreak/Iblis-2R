// A protobuf 2.6 generated message's ByteSize
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14110AD10 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14110AD10::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed64
    if (has_bit0()) {
      total_size += 1 + 8;
    }

    // optional fixed64
    if (has_bit1()) {
      total_size += 1 + 8;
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110AD10>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110AD10
__declspec(noinline) int MessageSize_14110AD10(const Message_14110AD10& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110AD10::ByteSize());
}

}  // namespace

class Message_14110AEB0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14110AEB0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit1()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit3()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit4()) {
      total_size += 1 + 1;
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110AEB0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110AEB0
__declspec(noinline) int MessageSize_14110AEB0(const Message_14110AEB0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110AEB0::ByteSize());
}

}  // namespace

class Message_14110AF80 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14110AF80::ByteSize() const {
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

    // optional fixed32
    if (has_bit2()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit3()) {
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110AF80>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110AF80
__declspec(noinline) int MessageSize_14110AF80(const Message_14110AF80& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110AF80::ByteSize());
}

}  // namespace

class Message_14118E0E0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14110AD10& field_18(const Message_14118E0E0* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14110AD10& field_20(const Message_14118E0E0* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14110AEB0& field_28(const Message_14118E0E0* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_14110AF80& field_30(const Message_14118E0E0* default_instance) const {
      return field_30_ != NULL ? *field_30_ : *default_instance->field_30_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14118E0E0* default_instance_;   // 0x0000000141D20C68
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14110AD10* field_18_;   // 0x18
    Message_14110AD10* field_20_;   // 0x20
    Message_14110AEB0* field_28_;   // 0x28
    Message_14110AF80* field_30_;   // 0x30
};

// 0x000000014118E0E0
int Message_14118E0E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Message_14118E0E0* default_instance = default_instance_;
    // optional .Message_14110AD10
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_14110AD10(this->field_18(default_instance));
    }

    // optional .Message_14110AD10
    if (has_field_20()) {
      total_size += 1 +
        MessageSize_14110AD10(this->field_20(default_instance));
    }

    // optional .Message_14110AEB0
    if (has_field_28()) {
      total_size += 1 +
        MessageSize_14110AEB0(this->field_28(default_instance));
    }

    // optional .Message_14110AF80
    if (has_field_30()) {
      total_size += 1 +
        MessageSize_14110AF80(this->field_30(default_instance));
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
