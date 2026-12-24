// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_14132A9D0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline int field6_size() const { return field6_.size(); }
    inline const ::google::protobuf::string& field6(int index) const { return field6_.Get(index); }
    inline int field7_size() const { return field7_.size(); }
    inline const ::google::protobuf::string& field7(int index) const { return field7_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::uint64 field4_;   // 0x50
    ::google::protobuf::string* field5_;   // 0x58
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field6_;   // 0x60
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field7_;   // 0x78
};

// 0x000000014132A9D0
void Message_14132A9D0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional StringMaybeAliased field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field1(), output);
  }

  // optional StringMaybeAliased field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field2(), output);
  }

  // optional StringMaybeAliased field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field3(), output);
  }

  // optional UInt64 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      4, this->field4(), output);
  }

  // optional StringMaybeAliased field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field5(), output);
  }

  // repeated String field6 = 6;
  for (int i = 0; i < this->field6_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      6, this->field6(i), output);
  }

  // repeated String field7 = 7;
  for (int i = 0; i < this->field7_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      7, this->field7(i), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
