# cesium-native-python

Python bindings for [Cesium Native](https://github.com/CesiumGS/cesium-native), the C++ SDK for 3D geospatial. This lets you load and process 3D Tiles, work with geospatial math, and stream terrain and imagery data from Python without having write C++.

Note, some functionality should be implemented in C++, so I hve done my best to make `cesium_native` extensible. You can create your own extension and compile it to `cesium_native.my_extension`. One example is the `ITaskProcessor`. Implementing this in python (unless you can figure out a better way) tends to lose a lot of performance due to GIL acquisitoin. For that reason I added a `NativeTaskProcessor` that is just a Thread Pool implementation.

## What's included

The bindings cover the major Cesium Native modules:

| Module | What you get |
|---|---|
| `cesium_native.geospatial` | `Ellipsoid`, `Cartographic`, coordinate conversions, bounding regions, projections |
| `cesium_native.geometry` | Rays, planes, bounding boxes/spheres, oriented bounding boxes, frustums, culling |
| `cesium_native.tiles` | 3D Tiles loading, tile selection, `Tileset`, `TilesetOptions`, metadata schemas |
| `cesium_native.gltf` | glTF model access — meshes, buffers, materials, extensions, EXT_mesh_features |
| `cesium_native.gltf.reader` / `.writer` | Read and write glTF/GLB files |
| `cesium_native.tiles.reader` / `.writer` | Read and write 3D Tiles tilesets and tile content |
| `cesium_native.raster_overlays` | Drape imagery over terrain — URL templates, Bing, ion, rasterized polygons |
| `cesium_native.quantized_mesh_terrain` | Quantized-mesh terrain tile loading |
| `cesium_native.client.ion` | Cesium ion REST API client (assets, tokens, geocoder) |
| `cesium_native.client.itwin` | iTwin asset access |
| `cesium_native.async_` | `AsyncSystem`, `Future`, asset accessor plumbing |
| `cesium_native.json` | Low-level JSON reader/writer |
| `cesium_native.utility` | `Uri`, `ErrorList`, `JsonValue`, `CreditSystem`, extensions |

NumPy arrays are used throughout for positions, transforms, and bulk data — no custom vector types.

## Requirements

- Python 3.11+
- CMake 3.15+
- A C++17 compiler (MSVC 2019+, GCC 11+, Clang 13+)
- NumPy

On Windows the build system uses the Visual Studio x64 generator automatically.

## Building from source

```bash
git clone --recurse-submodules https://github.com/calebbuffa/cesium-native-python.git
cd cesium-native-python
pip install .
```

The first build is slow — Cesium Native and its dependencies (abseil, draco, s2geometry, etc.) all compile from source. Subsequent builds are incremental.

If you already have the repo cloned without submodules:

```bash
git submodule update --init --recursive
```

## HTTPS on Linux

The Linux wheels carry their own libcurl, whose compiled-in CA bundle path is
Red Hat's `/etc/pki/tls/certs/ca-bundle.crt`. `CurlAssetAccessor` therefore
looks for a bundle itself when `CurlAssetAccessorOptions.certificate_file` is
left empty: `CURL_CA_BUNDLE` or `SSL_CERT_FILE` if set, else the first existing
system bundle (Red Hat, Debian/Ubuntu/Arch, SUSE, Alpine paths). Set
`certificate_file` explicitly to use another bundle, for example
`certifi.where()`.

## Quick start

```python
import cesium_native

# Coordinate conversion
wgs84 = cesium_native.Ellipsoid.WGS84
cart = cesium_native.Cartographic(longitude=-1.3194, latitude=0.6983, height=0.0)
ecef = wgs84.cartographic_to_cartesian(cart)

# Load a tileset from Cesium ion
from cesium_native.async_ import AsyncSystem, IAssetAccessor
from cesium_native.tiles.selection import Tileset, TilesetOptions

async_system = AsyncSystem(...)
options = TilesetOptions()
tileset = Tileset.from_cesium_ion(async_system, asset_accessor, asset_id, ion_token, options, ...)
```

## Project layout

```
csrc/CesiumNative/   # pybind11 binding sources, one file per module
python/cesium_native/       # Python package with .pyi stubs
extern/cesium-native # Cesium Native submodule
extern/libzip        # libzip submodule (used for 3D Tiles zip/3tz support)
```

## License

Apache 2.0 — see [LICENSE](LICENSE).
