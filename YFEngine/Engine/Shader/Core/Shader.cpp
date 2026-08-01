#include "Shader.h"

void FShader::BuildShader(const wstring& InFileName, const string& InEntryFunName, const string& InShaderVersion)
{
    UINT D3DCompileFLAG;
    #ifdef _DEBUG
    D3DCompileFLAG = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
    #else
    D3DCompileFLAG = 0;
    #endif

    ComPtr<ID3DBlob> ErrorBlob;
    
    const HRESULT CompileResult = D3DCompileFromFile(
        InFileName.c_str(),
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        InEntryFunName.c_str(),
        InShaderVersion.c_str(),
        D3DCompileFLAG,
        0,
        &ShaderCode,
        &ErrorBlob
        );

    ANALYSIS_ERROR_BLOB(CompileResult, ErrorBlob);
}
