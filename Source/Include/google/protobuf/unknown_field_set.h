// google::protobuf::UnknownFieldSet as protobuf 2.5/2.6 declares it (BSD-3-Clause, Google Inc.): the
// _unknown_fields_ member of every generated message. Only what the image's messages use, with its address.
#pragma once

namespace google {
namespace protobuf {

class UnknownField;

class UnknownFieldSet
{
public:
    ~UnknownFieldSet();   // 0x0000000140A7CCF0

    void AddVarint(int number, unsigned long long value);   // 0x0000000140A7D050

private:
    void* fields_;        // std::vector<UnknownField>* in 2.6
};

}  // namespace protobuf
}  // namespace google
