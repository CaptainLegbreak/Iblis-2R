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

class Message_14110A2F0 : public ::google::protobuf::Message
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

__forceinline int Message_14110A2F0::ByteSize() const {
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110A2F0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110A2F0
__declspec(noinline) int MessageSize_14110A2F0(const Message_14110A2F0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110A2F0::ByteSize());
}

}  // namespace

class Message_1410F4C10_58 : public ::google::protobuf::Message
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

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1410F4C10_58::ByteSize() const {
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

class Message_1410F4C10 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit6() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_14110A2F0& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_14110A2F0& field_38(int index) const { return field_38_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline const Message_1410F4C10_58& field_58(int index) const { return field_58_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x20 - 0x18];
    ::google::protobuf::RepeatedPtrField< Message_14110A2F0 > field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_14110A2F0 > field_38_;   // 0x38
    char aUnknown050[0x58 - 0x50];
    ::google::protobuf::RepeatedPtrField< Message_1410F4C10_58 > field_58_;   // 0x58
};

// 0x00000001410F4C10
int Message_1410F4C10::ByteSize() const {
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
    if (has_bit6()) {
      total_size += 1 + 4;
    }

  }
  // repeated .Message_14110A2F0
  total_size += 1 * this->field_20_size();
  for (int i = 0; i < this->field_20_size(); i++) {
    total_size += MessageSize_14110A2F0(this->field_20(i));
  }

  // repeated .Message_14110A2F0
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += MessageSize_14110A2F0(this->field_38(i));
  }

  // repeated .Message_1410F4C10_58
  total_size += 1 * this->field_58_size();
  for (int i = 0; i < this->field_58_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_58(i).Message_1410F4C10_58::ByteSize());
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
