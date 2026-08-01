#pragma once
#include "../EngineMinimal.h"

class FShader
{
public:

    /*
     * @param InFileName-Shader file
     * @param InEntryFunName-Shader Entry Function Name
     * @param InShaderVersion-ShaderVersion, Normally "vs_5_0" 
     */
    void BuildShader(const wstring& InFileName, const string& InEntryFunName, const string& InShaderVersion);


    LPVOID GetShaderCodePointer(){return ShaderCode->GetBufferPointer();};
    SIZE_T GetShaderCodeSize(){return ShaderCode->GetBufferSize();};
private:
    ComPtr<ID3DBlob> ShaderCode;
};
