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

// WireFormatLite::StringSize, which our inliner would leave a call where the image has it inlined twice
static __forceinline int StringSizeInline(const ::google::protobuf::string& value) {
  return ::google::protobuf::io::CodedOutputStream::VarintSize32(value.size()) + value.size();
}

class Message_1411AD2E0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
};

__forceinline int Message_1411AD2E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
      total_size += 1 + 4;
    }

    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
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

// WireFormatLite::MessageSizeNoVirtual<Message_1411AD2E0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001411AD2E0
__declspec(noinline) int MessageSize_1411AD2E0(const Message_1411AD2E0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1411AD2E0::ByteSize());
}

}  // namespace

class Message_1411C4C20 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { ::google::protobuf::uint64 case2_; ::google::protobuf::string* case4_; ::google::protobuf::string* case5_; ::google::protobuf::uint64 case6_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

__forceinline int Message_1411C4C20::ByteSize() const {
  int total_size = 0;

  switch (static_cast<int>(union_18_case_)) {
    // optional bool = 1;
    case 1: {
      total_size += 1 + 1;
      break;
    }
    // optional uint64 = 2;
    case 2: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(union_18_.case2_);
      break;
    }
    // optional fixed64 = 3;
    case 3: {
      total_size += 1 + 8;
      break;
    }
    // optional string = 4;
    case 4: {
      total_size += 1 +
        StringSizeInline(*union_18_.case4_);
      break;
    }
    // optional string = 5;
    case 5: {
      total_size += 1 +
        StringSizeInline(*union_18_.case5_);
      break;
    }
    // optional uint64 = 6;
    case 6: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(union_18_.case6_);
      break;
    }
    case 0: {
      break;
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

// WireFormatLite::MessageSizeNoVirtual<Message_1411C4C20>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001411C4C20
__declspec(noinline) int MessageSize_1411C4C20(const Message_1411C4C20& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1411C4C20::ByteSize());
}

}  // namespace

class Message_1411ACCC0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411C4C20& field_20() const {
      return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411ACCC0* default_instance_;   // 0x0000000141E0FB88
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    Message_1411C4C20* field_20_;   // 0x20
};

__forceinline int Message_1411ACCC0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional .Message_1411C4C20
    if (has_field_20()) {
      total_size += 1 +
        MessageSize_1411C4C20(this->field_20());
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

// WireFormatLite::MessageSizeNoVirtual<Message_1411ACCC0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001411ACCC0
__declspec(noinline) int MessageSize_1411ACCC0(const Message_1411ACCC0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1411ACCC0::ByteSize());
}

}  // namespace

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

class Message_1411A2D90 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411AD2E0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_1411ACCC0& field_28(int index) const { return field_28_.Get(index); }
    inline int field_40_size() const { return field_40_.size(); }
    inline const Message_14118E530& field_40(int index) const { return field_40_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411A2D90* default_instance_;   // 0x0000000141E0FA08
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411AD2E0* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_14118E530 > field_40_;   // 0x40
};

// 0x00000001411A2D90
int Message_1411A2D90::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411AD2E0
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_1411AD2E0(this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional fixed32
    if (has_bit2()) {
      total_size += 1 + 4;
    }

  }
  // repeated .Message_1411ACCC0
  total_size += 1 * this->field_28_size();
  for (int i = 0; i < this->field_28_size(); i++) {
    total_size += MessageSize_1411ACCC0(this->field_28(i));
  }

  // repeated .Message_14118E530
  total_size += 1 * this->field_40_size();
  for (int i = 0; i < this->field_40_size(); i++) {
    total_size += MessageSize_14118E530(this->field_40(i));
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
