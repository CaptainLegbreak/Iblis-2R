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

class Message_1412B5050 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline ::google::protobuf::uint32 field_20(int index) const { return field_20_.Get(index); }
    inline int field_40_size() const { return field_40_.size(); }
    inline ::google::protobuf::uint32 field_40(int index) const { return field_40_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline ::google::protobuf::uint32 field_58(int index) const { return field_58_.Get(index); }
    inline int field_70_size() const { return field_70_.size(); }
    inline ::google::protobuf::uint32 field_70(int index) const { return field_70_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_20_;   // 0x20
    mutable int _field_20_cached_byte_size_;   // 0x30
    char aUnknown034[0x38 - 0x34];
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_40_;   // 0x40
    mutable int _field_40_cached_byte_size_;   // 0x50
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_58_;   // 0x58
    mutable int _field_58_cached_byte_size_;   // 0x68
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_70_;   // 0x70
    mutable int _field_70_cached_byte_size_;   // 0x80
};

// 0x00000001412B5050
int Message_1412B5050::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit3()) {
      total_size += 1 + 1;
    }

    // optional uint32
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_38());
    }

  }
  // repeated uint32 [packed = true]
  {
    int data_size = 0;
    for (int i = 0; i < this->field_20_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt32Size(
        this->field_20(i));
    }
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _field_20_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
  }

  // repeated uint32 [packed = true]
  {
    int data_size = 0;
    for (int i = 0; i < this->field_40_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt32Size(
        this->field_40(i));
    }
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _field_40_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
  }

  // repeated uint32 [packed = true]
  {
    int data_size = 0;
    for (int i = 0; i < this->field_58_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt32Size(
        this->field_58(i));
    }
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _field_58_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
  }

  // repeated uint32 [packed = true]
  {
    int data_size = 0;
    for (int i = 0; i < this->field_70_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt32Size(
        this->field_70(i));
    }
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _field_70_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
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
