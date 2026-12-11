// Bind the OCCT operations exercised by mdo_agent_wing. No visualization module is loaded.
#include <pybind11/pybind11.h>
#include <Bnd_Box.hxx>
#include <BRep_Tool.hxx>
#include <BRepAdaptor_Curve.hxx>
#include <BRepAlgoAPI_Section.hxx>
#include <BRepBndLib.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <IGESControl_Reader.hxx>
#include <Poly_Triangulation.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Edge.hxx>
#include <gp_Pln.hxx>

namespace py = pybind11;
struct Mesh { occ::handle<Poly_Triangulation> data; };

PYBIND11_MODULE(_native, m) {
    auto gp = m.def_submodule("gp");
    py::class_<gp_Trsf>(gp, "gp_Trsf");
    py::class_<gp_Dir>(gp, "gp_Dir").def(py::init<double,double,double>());
    py::class_<gp_Pnt>(gp, "gp_Pnt")
        .def(py::init<double,double,double>())
        .def("Distance", &gp_Pnt::Distance)
        .def("Transformed", &gp_Pnt::Transformed)
        .def("Coord", [](const gp_Pnt& p){ return py::make_tuple(p.X(),p.Y(),p.Z()); });
    py::class_<gp_Pln>(gp, "gp_Pln").def(py::init<const gp_Pnt&,const gp_Dir&>());
    auto topo = m.def_submodule("TopoDS");
    py::class_<TopoDS_Shape>(topo,"TopoDS_Shape");
    py::class_<TopoDS_Face,TopoDS_Shape>(topo,"TopoDS_Face");
    py::class_<TopoDS_Edge,TopoDS_Shape>(topo,"TopoDS_Edge");
    auto cast = topo.def_submodule("TopoDS");
    cast.def("Face_s", [](const TopoDS_Shape& s){return TopoDS::Face(s);});
    cast.def("Edge_s", [](const TopoDS_Shape& s){return TopoDS::Edge(s);});
    auto kinds = m.def_submodule("TopAbs");
    py::enum_<TopAbs_ShapeEnum>(kinds,"TopAbs_ShapeEnum")
        .value("TopAbs_FACE",TopAbs_FACE).value("TopAbs_EDGE",TopAbs_EDGE).export_values();
    py::class_<TopExp_Explorer>(m.def_submodule("TopExp"),"TopExp_Explorer")
        .def(py::init<const TopoDS_Shape&,TopAbs_ShapeEnum>())
        .def("More",&TopExp_Explorer::More).def("Next",&TopExp_Explorer::Next)
        .def("Current",[](TopExp_Explorer& e){return e.Current();});
    py::class_<IGESControl_Reader>(m.def_submodule("IGESControl"),"IGESControl_Reader")
        .def(py::init<>())
        .def("ReadFile",[](IGESControl_Reader& r,const char* path){return int(r.ReadFile(path));})
        .def("TransferRoots",[](IGESControl_Reader& r){return r.TransferRoots();})
        .def("OneShape",[](IGESControl_Reader& r){return r.OneShape();});
    m.def_submodule("IFSelect").attr("IFSelect_RetDone") = int(IFSelect_RetDone);
    py::class_<Bnd_Box>(m.def_submodule("Bnd"),"Bnd_Box")
        .def(py::init<>()).def("CornerMin",&Bnd_Box::CornerMin).def("CornerMax",&Bnd_Box::CornerMax);
    m.def_submodule("BRepBndLib").def_submodule("BRepBndLib")
        .def("AddOptimal_s",&BRepBndLib::AddOptimal);
    py::class_<BRepAdaptor_Curve>(m.def_submodule("BRepAdaptor"),"BRepAdaptor_Curve")
        .def(py::init<const TopoDS_Edge&>()).def("Value",&BRepAdaptor_Curve::Value)
        .def("FirstParameter",&BRepAdaptor_Curve::FirstParameter)
        .def("LastParameter",&BRepAdaptor_Curve::LastParameter);
    py::class_<BRepAlgoAPI_Section>(m.def_submodule("BRepAlgoAPI"),"BRepAlgoAPI_Section")
        .def(py::init<const TopoDS_Shape&,const gp_Pln&,bool>())
        .def("Build",[](BRepAlgoAPI_Section& s){s.Build();})
        .def("Shape",[](BRepAlgoAPI_Section& s){return s.Shape();});
    py::class_<BRepMesh_IncrementalMesh>(m.def_submodule("BRepMesh"),"BRepMesh_IncrementalMesh")
        .def(py::init<const TopoDS_Shape&,double,bool,double,bool>());
    py::class_<TopLoc_Location>(m.def_submodule("TopLoc"),"TopLoc_Location")
        .def(py::init<>()).def("Transformation",&TopLoc_Location::Transformation);
    auto brep = m.def_submodule("BRep");
    py::class_<Poly_Triangle>(brep,"Poly_Triangle")
        .def("Get",[](const Poly_Triangle& t){int a,b,c; t.Get(a,b,c);return py::make_tuple(a,b,c);});
    py::class_<Mesh>(brep,"Poly_Triangulation")
        .def("NbNodes",[](const Mesh& v){return v.data->NbNodes();})
        .def("NbTriangles",[](const Mesh& v){return v.data->NbTriangles();})
        .def("Node",[](const Mesh& v,int i){return v.data->Node(i);})
        .def("Triangle",[](const Mesh& v,int i){return v.data->Triangle(i);});
    brep.def_submodule("BRep_Tool").def("Triangulation_s",
        [](const TopoDS_Face& face,TopLoc_Location& loc)->py::object {
            auto mesh = BRep_Tool::Triangulation(face,loc);
            return mesh.IsNull() ? py::none() : py::cast(Mesh{mesh});
        });
}
