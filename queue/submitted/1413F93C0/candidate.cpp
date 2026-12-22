// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

// non-original: an empty check of the text, which gives the original's order of base and index in the element load
inline void VerifyText(const char* pData, int nSize)
{
    (void)pData;
    (void)nSize;
}

class Message_1413F93C0 : public ::google::protobuf::MessageLite
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const ::google::protobuf::string& field1(int index) const { return field1_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field1_;   // 0x38
};

// 0x00000001413F93C0
void Message_1413F93C0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated Bytes field1 = 1;
  for (int i = 0; i < this->field1_size(); i++) {
    VerifyText(this->field1(i).data(), this->field1(i).length());
    ::google::protobuf::internal::WireFormatLite::WriteBytes(
      1, this->field1(i), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
