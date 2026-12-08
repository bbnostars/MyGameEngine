#pragma once
namespace MyEngine
{
    enum class FileMode
    {
        Read,
        Write,
        Append,
        ReadUpdate,
        WriteUpdate,
        AppendUpdate,

        ReadBinary,
        WriteBinary,
        AppendBinary
    };
}