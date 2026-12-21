// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14128FBB0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"


enum Object_14128F980_Field1 {
  Object_14128F980_Field1_1 = 1,
  Object_14128F980_Field1_2 = 2
};

inline bool Object_14128F980_Field1_IsValid(int value) {
  switch(value) {
    case 1:
    case 2:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x000000014128F980 (its deleting destructor)
class Object_14128F980 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline Object_14128F980_Field1 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline void set_field1(Object_14128F980_Field1 value) {
      assert(Object_14128F980_Field1_IsValid(value));
      set_has_field1();
      field1_ = value;
    }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline ::google::protobuf::string* mutable_field5() {
      set_has_field5();
      if (field5_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field5_;
    }

    Object_14128F980();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014128FBB0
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
    Object_14128F980_Field1 field1_;
    bool field2_;
    bool field3_;
    bool field4_;
    ::google::protobuf::string* field5_;
};

// 0x0000000141290160
int Object_14128F980::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional enum Object_14128F980_Field1 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field1());
    }

    // optional bool field2 = 2;
    if (has_field2()) {
      total_size += 1 + 1;
    }

    // optional bool field3 = 3;
    if (has_field3()) {
      total_size += 1 + 1;
    }

    // optional bool field4 = 4;
    if (has_field4()) {
      total_size += 1 + 1;
    }

    // optional string field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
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
