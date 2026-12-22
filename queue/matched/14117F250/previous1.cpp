// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14117ED10).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"


enum Object_14117EBA0_Field6 {
  Object_14117EBA0_Field6_0 = 0,
  Object_14117EBA0_Field6_1 = 1,
  Object_14117EBA0_Field6_2 = 2
};

inline bool Object_14117EBA0_Field6_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
      return true;
    default:
      return false;
  }
}

class Object_14117EBA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline Object_14117EBA0_Field6 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline void set_field6(Object_14117EBA0_Field6 value) {
      assert(Object_14117EBA0_Field6_IsValid(value));
      set_has_field6();
      field6_ = value;
    }

    Object_14117EBA0();
    virtual ~Object_14117EBA0() {}

    Object_14117EBA0* New() const;   // 0x000000014117EC10
    void Clear();   // 0x000000014117EC90
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014117ED10
    int ByteSize() const;
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014117F040
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014117F170
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x000000014117F320
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x000000014117F460

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field3_;
    bool field4_;
    bool field5_;
    bool field7_;
    Object_14117EBA0_Field6 field6_;
};

// 0x000000014117F250
int Object_14117EBA0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool field3 = 3;
    if (has_field3()) {
      total_size += 1 + 1;
    }

    // optional bool field4 = 4;
    if (has_field4()) {
      total_size += 1 + 1;
    }

    // optional bool field5 = 5;
    if (has_field5()) {
      total_size += 1 + 1;
    }

    // optional enum Object_14117EBA0_Field6 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field6());
    }

    // optional bool field7 = 7;
    if (has_field7()) {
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
