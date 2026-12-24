// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// wire_format_lite.cc's, inlined by link-time code generation
__forceinline void WireFormatLite::WriteMessage(int field_number,
                                                const MessageLite& value,
                                                io::CodedOutputStream* output) {
  WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);
  const int size = value.GetCachedSize();
  output->WriteVarint32(size);
  value.SerializeWithCachedSizes(output);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14148E0B0 : public ::google::protobuf::MessageLite
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const ::google::protobuf::MessageLite& field1(int index) const { return field1_.Get(index); }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline int field5_size() const { return field5_.size(); }
    inline const ::google::protobuf::MessageLite& field5(int index) const { return field5_.Get(index); }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field6() const { return field6_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field1_;   // 0x38
    ::google::protobuf::uint64 field2_;   // 0x50
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field5_;   // 0x58
    ::google::protobuf::uint32 field6_;   // 0x70
};

// 0x000000014148E0B0
void Message_14148E0B0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated Message field1 = 1;
  for (int i = 0; i < this->field1_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      1, this->field1(i), output);
  }

  // optional UInt64 field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      2, this->field2(), output);
  }

  // repeated Message field5 = 5;
  for (int i = 0; i < this->field5_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      5, this->field5(i), output);
  }

  // optional UInt32 field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      6, this->field6(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
