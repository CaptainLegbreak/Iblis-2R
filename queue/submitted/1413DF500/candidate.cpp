// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

namespace google
{
namespace protobuf
{
namespace internal
{

// wire_format_lite.cc's, inlined by link-time code generation
__forceinline void WireFormatLite::WriteMessage(int field_number,
                                                const MessageLite& value,
                                                io::CodedOutputStream* output)
{
    WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);
    const int size = value.GetCachedSize();
    output->WriteVarint32(size);
    value.SerializeWithCachedSizes(output);
}

} // namespace internal
} // namespace protobuf
} // namespace google

class Message_1413DF500 : public ::google::protobuf::MessageLite
{
  public:
    inline int field1_size() const
    {
        return field1_.size();
    }
    inline const ::google::protobuf::MessageLite& field1(int index) const
    {
        return field1_.Get(index);
    }
    inline int field2_size() const
    {
        return field2_.size();
    }
    inline const ::google::protobuf::string& field2(int index) const
    {
        return field2_.Get(index);
    }
    inline const ::google::protobuf::string& unknown_fields() const
    {
        return _unknown_fields_;
    }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;

  private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField<::google::protobuf::MessageLite> field1_; // 0x38
    ::google::protobuf::RepeatedPtrField<::google::protobuf::string> field2_;      // 0x50
};

// 0x00000001413DF500
void Message_1413DF500::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const
{
    // repeated Message field1 = 1;
    for (int i = 0; i < this->field1_size(); i++)
    {
        ::google::protobuf::internal::WireFormatLite::WriteMessage(
            1, this->field1(i), output);
    }
    // non-original: a lambda around the code; the original probably inlined a helper here
    [&]() -> void
    {

    // repeated String field2 = 2;
    for (int i = 0; i < this->field2_size(); i++)
    {
        ::google::protobuf::internal::WireFormatLite::WriteString(
            2, this->field2(i), output);
    }

    output->WriteRaw(unknown_fields().data(),
                     static_cast<int>(unknown_fields().size()));
    }();
}
