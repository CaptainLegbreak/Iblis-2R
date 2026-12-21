// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x140D7DF10).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_140748F50 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140749520
};
class Message_14075B8D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014075C000
};
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
class Message_14073FB60 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407408A0
};



namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_14075B8D0>(const Message_14075B8D0& value) {
  return LengthDelimitedSize(value.Message_14075B8D0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google
// the message whose vtable at slot 0 has 0x0000000140D7DD10 (its deleting destructor)
class Object_140D7DD10 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140748F50& field1(const Object_140D7DD10* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_14073FB60& field6(const Object_140D7DD10* default_instance) const {
      return field6_ != NULL ? *field6_ : *default_instance->field6_;
    }
    inline int field2_size() const { return field2_.nSize; }
    inline const Message_14075B8D0& field2(int index) const {
      return *static_cast<const Message_14075B8D0*>(field2_.ppElements[index]);
    }
    inline int field3_size() const { return field3_.nSize; }
    inline const Message_14075B8D0& field3(int index) const {
      return *static_cast<const Message_14075B8D0*>(field3_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140D7DD10* default_instance_;   // 0x0000000141DEB900
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    Message_14073FB60* mutable_field6();   // 0x0000000140C82400

    Object_140D7DD10();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000140D7DF10
    int ByteSize() const;

private:
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140748F50* field1_;
    RepeatedPtrField_14015C740 field2_;
    RepeatedPtrField_14015C740 field3_;
    ::google::protobuf::uint64 field4_;
    ::google::protobuf::uint64 field5_;
    Message_14073FB60* field6_;
};

// 0x0000000140D7E670
int Object_140D7DD10::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_140D7DD10* default_instance = default_instance_;
    // optional .Message_140748F50 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional uint64 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field4());
    }

    // optional uint64 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field5());
    }

    // optional .Message_14073FB60 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field6(default_instance));
    }

  }
  // repeated .Message_14075B8D0 field2 = 2;
  total_size += 1 * this->field2_size();
  for (int i = 0; i < this->field2_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field2(i));
  }

  // repeated .Message_14075B8D0 field3 = 3;
  total_size += 1 * this->field3_size();
  for (int i = 0; i < this->field3_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field3(i));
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
