#include "BindingsRegistry.h"

#include <Cesium3DTilesContent/registerAllTileContentTypes.h>

#include <pybind11/pybind11.h>

namespace py = pybind11;

PYBIND11_MODULE(_native, m) {
  m.doc() = "Compiled C++ bindings for cesium-native";

  // Without this every tile is "unknown content" until the caller remembers
  // to call cesium_native.tiles.content.register_all_tile_content_types(); do it
  // once here (the call is idempotent, calling it again is harmless).
  Cesium3DTilesContent::registerAllTileContentTypes();

  // Canonical Python-facing submodules.
  auto async_ = m.def_submodule("async_", "CesiumAsync");
  auto tiles = m.def_submodule("tiles", "Cesium3DTiles");
  auto tilesContent = tiles.def_submodule("content", "Cesium3DTilesContent");
  auto tilesReader = tiles.def_submodule("reader", "Cesium3DTilesReader");
  auto tilesSelection =
      tiles.def_submodule("selection", "Cesium3DTilesSelection");
  auto tilesWriter = tiles.def_submodule("writer", "Cesium3DTilesWriter");
  auto curl = m.def_submodule("curl", "CesiumCurl");
  auto geometry = m.def_submodule("geometry", "CesiumGeometry");
  auto geospatial = m.def_submodule("geospatial", "CesiumGeospatial");
  auto gltf = m.def_submodule("gltf", "CesiumGltf");
  auto gltfContent = gltf.def_submodule("content", "CesiumGltfContent");
  auto gltfReader = gltf.def_submodule("reader", "CesiumGltfReader");
  auto gltfWriter = gltf.def_submodule("writer", "CesiumGltfWriter");
  auto json = m.def_submodule("json", "CesiumJson");
  auto jsonReader = json.def_submodule("reader", "CesiumJsonReader");
  auto jsonWriter = json.def_submodule("writer", "CesiumJsonWriter");
  auto quantizedMeshTerrain =
      m.def_submodule("quantized_mesh_terrain", "CesiumQuantizedMeshTerrain");
  auto rasterOverlays =
      m.def_submodule("raster_overlays", "CesiumRasterOverlays");
  auto utility = m.def_submodule("utility", "CesiumUtility");
  auto vectorData = m.def_submodule("vector_data", "CesiumVectorData");
  auto client = m.def_submodule("client", "Cesium client APIs");
  auto clientCommon = client.def_submodule("common", "CesiumClientCommon");
  auto clientIon = client.def_submodule("ion", "CesiumIonClient");
  auto clientItwin = client.def_submodule("itwin", "CesiumITwinClient");

  // Register submodules in sys.modules so `from cesium_native.X import Y` works.
  auto modules = py::module_::import("sys").attr("modules");
  modules["cesium_native.async_"] = async_;
  modules["cesium_native.tiles"] = tiles;
  modules["cesium_native.tiles.content"] = tilesContent;
  modules["cesium_native.tiles.reader"] = tilesReader;
  modules["cesium_native.tiles.selection"] = tilesSelection;
  modules["cesium_native.tiles.writer"] = tilesWriter;
  modules["cesium_native.curl"] = curl;
  modules["cesium_native.geometry"] = geometry;
  modules["cesium_native.geospatial"] = geospatial;
  modules["cesium_native.gltf"] = gltf;
  modules["cesium_native.gltf.content"] = gltfContent;
  modules["cesium_native.gltf.reader"] = gltfReader;
  modules["cesium_native.gltf.writer"] = gltfWriter;
  modules["cesium_native.json"] = json;
  modules["cesium_native.json.reader"] = jsonReader;
  modules["cesium_native.json.writer"] = jsonWriter;
  modules["cesium_native.quantized_mesh_terrain"] = quantizedMeshTerrain;
  modules["cesium_native.raster_overlays"] = rasterOverlays;
  modules["cesium_native.utility"] = utility;
  modules["cesium_native.vector_data"] = vectorData;
  modules["cesium_native.client"] = client;
  modules["cesium_native.client.common"] = clientCommon;
  modules["cesium_native.client.ion"] = clientIon;
  modules["cesium_native.client.itwin"] = clientItwin;

  // utility must come before gltf so ExtensibleObject is registered first.
  initUtilityBindings(utility);
  initAsyncBindings(async_);
  initTiles3dBindings(tiles);
  initGeometryBindings(geometry);
  initGeospatialBindings(geospatial);
  initTiles3dContentBindings(tilesContent);
  initTiles3dReaderBindings(tilesReader);
  initTiles3dWriterBindings(tilesWriter);
  initGltfReaderBindings(gltfReader);
  initTiles3dSelectionBindings(tilesSelection);
  initCurlBindings(curl);
  initGltfBindings(gltf);
  initGltfContentBindings(gltfContent);
  initGltfWriterBindings(gltfWriter);
  initJsonReaderBindings(jsonReader);
  initJsonWriterBindings(jsonWriter);
  initQuantizedMeshTerrainBindings(quantizedMeshTerrain);
  initRasterOverlaysBindings(rasterOverlays);
  initVectorDataBindings(vectorData);
  initClientCommonBindings(clientCommon);
  initIonClientBindings(clientIon);
  initITwinClientBindings(clientItwin);
}
