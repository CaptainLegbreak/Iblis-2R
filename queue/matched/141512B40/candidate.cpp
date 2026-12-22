// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_141512B40 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field20() const { return *field20_; }
    inline bool has_field21() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field21() const { return *field21_; }
    inline int field100_size() const { return field100_.size(); }
    inline const ::google::protobuf::string& field100(int index) const { return field100_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::string* field4_;   // 0x50
    ::google::protobuf::string* field5_;   // 0x58
    ::google::protobuf::string* field10_;   // 0x60
    ::google::protobuf::string* field20_;   // 0x68
    ::google::protobuf::string* field21_;   // 0x70
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field100_;   // 0x78
};

// 0x0000000141512B40
void Message_141512B40::SerializeWithCachedSizes(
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

  // optional StringMaybeAliased field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->field4(), output);
  }

  // optional StringMaybeAliased field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field5(), output);
  }

  // optional StringMaybeAliased field10 = 10;
    [&]() -> void
    {
        if (has_field10()) {
        ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
          10, this->field10(), output);
      }

      // optional StringMaybeAliased field20 = 20;
      if (has_field20()) {
        ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
          20, this->field20(), output);
      }

      // optional StringMaybeAliased field21 = 21;
      if (has_field21()) {
        ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
          21, this->field21(), output);
      }

      // repeated String field100 = 100;
      for (int i = 0; i < this->field100_size(); i++) {
        ::google::protobuf::internal::WireFormatLite::WriteString(
          100, this->field100(i), output);
      }

      output->WriteRaw(unknown_fields().data(),
                       static_cast<int>(unknown_fields().size()));
    }();
}
