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

// WireFormatLite::StringSize, which our inliner would leave a call where the image has it inlined
static __forceinline int StringSizeInline(const ::google::protobuf::string& value) {
  return ::google::protobuf::io::CodedOutputStream::VarintSize32(value.size()) + value.size();
}

// WireFormatLite::LengthDelimitedSize, which our inliner would leave a call where the image has it inlined
static __forceinline int LengthDelimitedSizeInline(int length) {
  return ::google::protobuf::io::CodedOutputStream::VarintSize32(length) + length;
}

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
    return LengthDelimitedSizeInline(value.Message_14110AD10::ByteSize());
}

}  // namespace

class Message_1411482D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14110AD10& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field_60() const { return *field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::string& field_68() const { return *field_68_; }
    inline bool has_bit9() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_14110AD10& field_20(int index) const { return field_20_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline ::google::protobuf::uint32 field_48(int index) const { return field_48_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411482D0* default_instance_;   // 0x0000000141D20978
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14110AD10* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_14110AD10 > field_20_;   // 0x20
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::uint32 field_3c_;   // 0x3C
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_48_;   // 0x48
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::string* field_60_;   // 0x60
    ::google::protobuf::string* field_68_;   // 0x68
    ::google::protobuf::string* field_70_;   // 0x70
};

// 0x00000001411482D0
int Message_1411482D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_38());
    }

    // optional .Message_14110AD10
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_14110AD10(this->field_18());
    }

    // optional string
    if (has_field_40()) {
      total_size += 1 +
        StringSizeInline(
          this->field_40());
    }

    // optional uint32
    if (has_field_3c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_3c());
    }

    // optional string
    if (has_field_58()) {
      total_size += 1 +
        StringSizeInline(
          this->field_58());
    }

    // optional string
    if (has_field_60()) {
      total_size += 1 +
        StringSizeInline(
          this->field_60());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional string
    if (has_field_68()) {
      total_size += 1 +
        StringSizeInline(
          this->field_68());
    }

    // optional bool
    if (has_bit9()) {
      total_size += 1 + 1;
    }

    // optional string
    if (has_field_70()) {
      // the length read once: the original sizes this last string as (total + varint) + (length + 1)
      int n = this->field_70().size();
      total_size += 1 + (::google::protobuf::io::CodedOutputStream::VarintSize32(n) + n);
    }

  }
  // repeated .Message_14110AD10
  total_size += 1 * this->field_20_size();
  for (int i = 0; i < this->field_20_size(); i++) {
    total_size += MessageSize_14110AD10(this->field_20(i));
  }

  // repeated uint32
  {
    int data_size = 0;
    for (int i = 0; i < this->field_48_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt32Size(
        this->field_48(i));
    }
    total_size += 1 * this->field_48_size() + data_size;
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
