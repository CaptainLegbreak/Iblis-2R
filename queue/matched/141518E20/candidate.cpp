// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_141518E20 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field100() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field100() const { return *field100_; }
    inline bool has_field101() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field101() const { return *field101_; }
    inline bool has_field102() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field102() const { return *field102_; }
    inline bool has_field103() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field103() const { return *field103_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::string* field100_;   // 0x50
    ::google::protobuf::string* field101_;   // 0x58
    ::google::protobuf::string* field102_;   // 0x60
    ::google::protobuf::string* field103_;   // 0x68
};

// 0x0000000141518E20
void Message_141518E20::SerializeWithCachedSizes(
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

  // optional StringMaybeAliased field100 = 100;
  if (has_field100()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      100, this->field100(), output);
  }

  // optional StringMaybeAliased field101 = 101;
  if (has_field101()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      101, this->field101(), output);
  }

  // optional StringMaybeAliased field102 = 102;
    [&]() -> void
    {
        if (has_field102()) {
        ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
          102, this->field102(), output);
      }

      // optional StringMaybeAliased field103 = 103;
      if (has_field103()) {
        ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
          103, this->field103(), output);
      }

      output->WriteRaw(unknown_fields().data(),
                       static_cast<int>(unknown_fields().size()));
    }();
}
