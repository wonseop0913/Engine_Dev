#include "pch.h"
#include "DebugManager.h"

#ifdef BULB_EDITOR
bool DebugRenderBodyFilter::ShouldDraw(const Body& inBody) const
{
	if (Bulb::DebugManager::IsPhysicsDebugRenderEnabled()) return true;

	return Bulb::EditorGUIManager::GetSelectedGameObject() == reinterpret_cast<GameObject*>(inBody.GetUserData())->shared_from_this();
}
#endif

Bulb::DebugManager* Bulb::DebugManager::s_instance = nullptr;

bool Bulb::DebugManager::_isPhysicsDebugRenderEnabled = false;
std::vector<DebugLog> Bulb::DebugManager::_debugLogs;
std::vector<VertexPC> Bulb::DebugManager::_vertices;
std::vector<UINT32> Bulb::DebugManager::_indices;

Bulb::DebugManager::~DebugManager()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - DebugManager\n";
#endif

	_vertexUploadBuffer.reset();
	_indexUploadBuffer.reset();
}

Bulb::DebugManager* Bulb::DebugManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new Bulb::DebugManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::DebugManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::DebugManager::Init()
{
	_vertexBufferView.StrideInBytes = sizeof(VertexPC);
	_indexBufferView.Format = DXGI_FORMAT_R32_UINT;

	_bufferVertexCount = DEFAULT_VERTEX_BUFFER_SIZE;
	_vertexUploadBuffer = make_unique<UploadBuffer<VertexPC>>(DEFAULT_VERTEX_BUFFER_SIZE, false);

	_vertexBufferView.BufferLocation = _vertexUploadBuffer->GetResource()->GetGPUVirtualAddress();
	_vertexBufferView.SizeInBytes = sizeof(VertexPC) * DEFAULT_VERTEX_BUFFER_SIZE;

	_bufferIndexCount = DEFAULT_INDEX_BUFFER_SIZE;
	_indexUploadBuffer = make_unique<UploadBuffer<UINT32>>(DEFAULT_INDEX_BUFFER_SIZE, false);

	_indexBufferView.BufferLocation = _indexUploadBuffer->GetResource()->GetGPUVirtualAddress();
	_indexBufferView.SizeInBytes = sizeof(UINT32) * DEFAULT_INDEX_BUFFER_SIZE;

	Initialize();

#ifdef BULB_EDITOR
	_debugRenderBodyFilter = new DebugRenderBodyFilter();
#endif
}

void Bulb::DebugManager::PreUpdate()
{
#ifdef BULB_EDITOR
	_vertices.clear();
	_indices.clear();
#endif
}

void Bulb::DebugManager::Update()
{
#ifdef BULB_EDITOR
	JPH::BodyManager::DrawSettings drawSettings;
	drawSettings.mDrawShapeWireframe = true;
	Bulb::PhysicsManager::GetPhysicsSystem()->DrawBodies(drawSettings, this, _debugRenderBodyFilter);
//	PHYSICS->GetPhysicsSystem()->DrawBodies(drawSettings, this);

	_vertexUploadBuffer->CopyData(_vertices.data(), _vertices.size());
	_indexUploadBuffer->CopyData(_indices.data(), _indices.size());
#endif
}

void Bulb::DebugManager::Render(ID3D12GraphicsCommandList* cmdList)
{
#ifdef BULB_EDITOR
	cmdList->IASetVertexBuffers(0, 1, &_vertexBufferView);
	cmdList->IASetIndexBuffer(&_indexBufferView);
	cmdList->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

	cmdList->DrawIndexedInstanced(_indices.size(), 1, 0, 0, 0);
#endif
}

void Bulb::DebugManager::DrawLine(RVec3Arg inFrom, RVec3Arg inTo, ColorArg inColor)
{
	_indices.push_back(_vertices.size());
	_indices.push_back(_vertices.size() + 1);

	_vertices.push_back(VertexPC(inFrom.GetX(), inFrom.GetY(), inFrom.GetZ(), inColor.r, inColor.g, inColor.b, inColor.a));
	_vertices.push_back(VertexPC(inTo.GetX(), inTo.GetY(), inTo.GetZ(), inColor.r, inColor.g, inColor.b, inColor.a));
}

void Bulb::DebugManager::DrawLine(Bulb::Vector3 from, Bulb::Vector3 to, Bulb::Color color)
{
	_indices.push_back(_vertices.size());
	_indices.push_back(_vertices.size() + 1);

	_vertices.push_back(VertexPC(from, color));
	_vertices.push_back(VertexPC(to, color));
}

void Bulb::DebugManager::DrawTriangle(RVec3Arg inV1, RVec3Arg inV2, RVec3Arg inV3, ColorArg inColor, ECastShadow inCastShadow)
{
	UINT32 start = _vertices.size();
	_indices.push_back(start);
	_indices.push_back(start + 1);
	_indices.push_back(start + 1);
	_indices.push_back(start + 2);
	_indices.push_back(start + 2);
	_indices.push_back(start);

	_vertices.push_back(VertexPC(inV1.GetX(), inV1.GetY(), inV1.GetZ(), inColor.r, inColor.g, inColor.b, inColor.a));
	_vertices.push_back(VertexPC(inV2.GetX(), inV2.GetY(), inV2.GetZ(), inColor.r, inColor.g, inColor.b, inColor.a));
	_vertices.push_back(VertexPC(inV3.GetX(), inV3.GetY(), inV3.GetZ(), inColor.r, inColor.g, inColor.b, inColor.a));
	//DrawLine(inV1, inV2, inColor);
	//DrawLine(inV2, inV3, inColor);
	//DrawLine(inV3, inV1, inColor);
}

void Bulb::DebugManager::DrawTriangle(Bulb::Vector3 v1, Bulb::Vector3 v2, Bulb::Vector3 v3, Bulb::Color color)
{
	UINT32 start = _vertices.size();
	_indices.push_back(start);
	_indices.push_back(start + 1);
	_indices.push_back(start + 1);
	_indices.push_back(start + 2);
	_indices.push_back(start + 2);
	_indices.push_back(start);

	_vertices.push_back(VertexPC(v1, color));
	_vertices.push_back(VertexPC(v2, color));
	_vertices.push_back(VertexPC(v3, color));
}

JPH::DebugRenderer::Batch Bulb::DebugManager::CreateTriangleBatch(const Triangle* inTriangles, int inTriangleCount)
{
	TriangleBatch* batch = new TriangleBatch;
	if (inTriangles == nullptr || inTriangleCount == 0)
		return batch;
	
	batch->triangles.assign(inTriangles, inTriangles + inTriangleCount);
	return batch;
}

JPH::DebugRenderer::Batch Bulb::DebugManager::CreateTriangleBatch(const Vertex* inVertices, int inVertexCount, const uint32* inIndices, int inIndexCount)
{
	TriangleBatch* batch = new TriangleBatch;

	if (inVertices == nullptr || inVertexCount == 0 || inIndices == nullptr || inIndexCount == 0)
		return batch;

	size_t triangleCount = inIndexCount / 3;
	batch->triangles.resize(triangleCount);
	for (size_t t = 0; t < triangleCount; ++t) {
		batch->triangles.push_back(JPH::DebugRenderer::Triangle());
		batch->triangles[t].mV[0] = inVertices[inIndices[t * 3 + 0]];
		batch->triangles[t].mV[1] = inVertices[inIndices[t * 3 + 1]];
		batch->triangles[t].mV[2] = inVertices[inIndices[t * 3 + 2]];
	}

	return batch;
}

void Bulb::DebugManager::DrawGeometry(RMat44Arg inModelMatrix, const AABox& inWorldSpaceBounds, float inLODScaleSq, ColorArg inModelColor, const GeometryRef& inGeometry, ECullMode inCullMode /*= ECullMode::CullBackFace*/, ECastShadow inCastShadow /*= ECastShadow::On*/, EDrawMode inDrawMode /*= EDrawMode::Solid*/)
{
	XMMATRIX world = XMLoadFloat4x4((XMFLOAT4X4*)&inModelMatrix);

	const TriangleBatch* triangleBatch = static_cast<const TriangleBatch *>(inGeometry->mLODs[0].mTriangleBatch.GetPtr());

	Bulb::Color color = { 0.0f, 1.0f, 0.0f, 1.0f };

	for (const JPH::DebugRenderer::Triangle& triangle : triangleBatch->triangles) {
		Bulb::Vector3 v0 = { triangle.mV[0].mPosition.x, triangle.mV[0].mPosition.y, triangle.mV[0].mPosition.z };
		Bulb::Vector3 v1 = { triangle.mV[1].mPosition.x, triangle.mV[1].mPosition.y, triangle.mV[1].mPosition.z };
		Bulb::Vector3 v2 = { triangle.mV[2].mPosition.x, triangle.mV[2].mPosition.y, triangle.mV[2].mPosition.z };
		v0 = v0 * world;
		v1 = v1 * world;
		v2 = v2 * world;

		DrawTriangle(v0, v1, v2, color);
	}
}

void Bulb::DebugManager::DrawText3D(RVec3Arg inPosition, const string_view& inString, ColorArg inColor /*= Color::sWhite*/, float inHeight /*= 0.5f*/)
{

}

void Bulb::DebugManager::Log(const string& message, std::source_location& loc)
{
	DebugLog logData = CreateDebugLogData(message, loc);
	logData.logLevel = LOG_INFO;

	_debugLogs.push_back(logData);
}

void Bulb::DebugManager::WarnLog(const string& message, std::source_location& loc)
{
	DebugLog logData = CreateDebugLogData(message, loc);
	logData.logLevel = LOG_WARN;

	_debugLogs.push_back(logData);
}

void Bulb::DebugManager::ErrorLog(const string& message, std::source_location& loc)
{
	DebugLog logData = CreateDebugLogData(message, loc);
	logData.logLevel = LOG_ERROR;

	_debugLogs.push_back(logData);
}

void Bulb::DebugManager::ExportDebugLogs()
{
	tinyxml2::XMLDocument doc;
	tinyxml2::XMLElement* mainElem = doc.NewElement("DebugLogs");
	doc.InsertFirstChild(mainElem);

	for (DebugLog& log : _debugLogs) {
		tinyxml2::XMLElement* logElem = mainElem->InsertNewChildElement("Log");
		logElem->SetText(log.message.c_str());
	}

	doc.SaveFile("DebugLog.xml");
}

DebugLog Bulb::DebugManager::CreateDebugLogData(const string& message, std::source_location& loc)
{
	string origin = loc.function_name();
	const auto parenPos = origin.find('(');
	string funcName = origin.substr(origin.substr(0, parenPos).rfind(' ') + 1);
	string className = funcName.substr(0, funcName.find(':'));

	return DebugLog(TIME->TotalTime(), message, className, funcName);
}
