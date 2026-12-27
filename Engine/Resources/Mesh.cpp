#include "pch.h"
#include "Mesh.h"

UINT Mesh::_totalMeshCount = 0;

Mesh::Mesh(shared_ptr<Geometry> geometry) : Super(ResourceType::Mesh), _geometry(geometry)
{
	_material = Bulb::ResourceManager::Get<Material>(L"Mat_Default");
	_id = _totalMeshCount;
	++_totalMeshCount;
	Bulb::RenderManager::AddMeshInfo(_id);
}

Mesh::~Mesh()
{
	vertexBufferGPU.Reset();
	indexBufferGPU.Reset();
	vertexBufferUploader.Reset();
	indexBufferUploader.Reset();
}

void Mesh::SetWeights(UINT boneId, vector<BoneWeight>& weights)
{
	_geometry->SetWeights(boneId, weights);

	const UINT vbByteSize = (UINT)_geometry->GetVertexCount() * sizeof(Vertex);

	if (vertexBufferGPU != nullptr && vertexBufferUploader != nullptr)
	{
		DXUtil::UpdateBuffer(vertexBufferGPU, vertexBufferUploader, _geometry->GetVertexData(), vbByteSize);
	}
}

void Mesh::IncreaseInstanceCount()
{
	_instanceCount++;
	Bulb::RenderManager::GetInstance()->UpdateMeshInstanceStartIndices();
}

void Mesh::DecreaseInstanceCount()
{
	_instanceCount--;
	Bulb::RenderManager::GetInstance()->UpdateMeshInstanceStartIndices();
}

void Mesh::CreateBuffer()
{
	if (vertexBufferGPU != nullptr || indexBufferGPU != nullptr)
		return;

	const UINT vbByteSize = (UINT)_geometry->GetVertexCount() * sizeof(Vertex);
	const UINT ibByteSize = (UINT)_geometry->GetIndexCount() * sizeof(UINT32);

	//ThrowIfFailed(D3DCreateBlob(vbByteSize, &this->vertexBufferCPU));
	//CopyMemory(this->vertexBufferCPU->GetBufferPointer(), _vertices.data(), vbByteSize);

	//ThrowIfFailed(D3DCreateBlob(ibByteSize, &this->indexBufferCPU));
	//CopyMemory(this->indexBufferCPU->GetBufferPointer(), _indices.data(), ibByteSize);

	GRAPHIC->UseGraphicsCommandList();

	vertexBufferGPU = DXUtil::CreateDefaultBuffer(GRAPHIC->GetDevice(),
		GRAPHIC->GetCommandList(), _geometry->GetVertexData(), vbByteSize, vertexBufferUploader);

	indexBufferGPU = DXUtil::CreateDefaultBuffer(GRAPHIC->GetDevice(),
		GRAPHIC->GetCommandList(), _geometry->GetIndexData(), ibByteSize, indexBufferUploader);

	{	// Vertex Buffer View Setting
		vertexBufferView.BufferLocation = vertexBufferGPU->GetGPUVirtualAddress();
		vertexBufferView.StrideInBytes = sizeof(Vertex);
		vertexBufferView.SizeInBytes = vbByteSize;
	}

	{	// Index Buffer View Setting
		indexBufferView.BufferLocation = indexBufferGPU->GetGPUVirtualAddress();
		indexBufferView.Format = DXGI_FORMAT_R32_UINT;
		indexBufferView.SizeInBytes = ibByteSize;
	}
}
