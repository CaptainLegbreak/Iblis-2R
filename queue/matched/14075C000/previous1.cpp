// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14075B8D0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

enum Object_14075B6A0_Field3 {
  Object_14075B6A0_Field3_0 = 0,
  Object_14075B6A0_Field3_1 = 1,
  Object_14075B6A0_Field3_2 = 2,
  Object_14075B6A0_Field3_3 = 3,
  Object_14075B6A0_Field3_4 = 4,
  Object_14075B6A0_Field3_5 = 5,
  Object_14075B6A0_Field3_6 = 6,
  Object_14075B6A0_Field3_7 = 7,
  Object_14075B6A0_Field3_8 = 8,
  Object_14075B6A0_Field3_9 = 9
};

inline bool Object_14075B6A0_Field3_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
  }
}

enum Object_14075B6A0_Field4 {
  Object_14075B6A0_Field4_0 = 0,
  Object_14075B6A0_Field4_1 = 1,
  Object_14075B6A0_Field4_2 = 2,
  Object_14075B6A0_Field4_3 = 3,
  Object_14075B6A0_Field4_4 = 4,
  Object_14075B6A0_Field4_5 = 5,
  Object_14075B6A0_Field4_6 = 6,
  Object_14075B6A0_Field4_7 = 7,
  Object_14075B6A0_Field4_8 = 8
};

inline bool Object_14075B6A0_Field4_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
      return true;
    default:
      return false;
  }
}

enum Object_14075B6A0_Field5 {
  Object_14075B6A0_Field5_0 = 0,
  Object_14075B6A0_Field5_1 = 1,
  Object_14075B6A0_Field5_2 = 2,
  Object_14075B6A0_Field5_3 = 3,
  Object_14075B6A0_Field5_4 = 4,
  Object_14075B6A0_Field5_5 = 5,
  Object_14075B6A0_Field5_6 = 6,
  Object_14075B6A0_Field5_7 = 7,
  Object_14075B6A0_Field5_8 = 8,
  Object_14075B6A0_Field5_9 = 9,
  Object_14075B6A0_Field5_10 = 10,
  Object_14075B6A0_Field5_11 = 11,
  Object_14075B6A0_Field5_12 = 12
};

inline bool Object_14075B6A0_Field5_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x000000014075B6A0 (its deleting destructor)
class Object_14075B6A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline Object_14075B6A0_Field3 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline Object_14075B6A0_Field4 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline Object_14075B6A0_Field5 field5() const { return field5_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline void set_field3(Object_14075B6A0_Field3 value) {
      assert(Object_14075B6A0_Field3_IsValid(value));
      set_has_field3();
      field3_ = value;
    }
    inline void set_field4(Object_14075B6A0_Field4 value) {
      assert(Object_14075B6A0_Field4_IsValid(value));
      set_has_field4();
      field4_ = value;
    }
    inline void set_field5(Object_14075B6A0_Field5 value) {
      assert(Object_14075B6A0_Field5_IsValid(value));
      set_has_field5();
      field5_ = value;
    }

    Object_14075B6A0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014075B8D0
    int ByteSize() const;

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field2_;
    ::google::protobuf::uint32 field1_;
    Object_14075B6A0_Field3 field3_;
    Object_14075B6A0_Field4 field4_;
    Object_14075B6A0_Field5 field5_;
};

// 0x000000014075C000
int Object_14075B6A0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field1());
    }

    // optional string field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field2());
    }

    // optional enum Object_14075B6A0_Field3 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field3());
    }

    // optional enum Object_14075B6A0_Field4 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field4());
    }

    // optional enum Object_14075B6A0_Field5 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field5());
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
