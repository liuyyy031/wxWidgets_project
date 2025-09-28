//#include <wx/wx.h>
//#include <wx/splitter.h>
//#include <wx/treectrl.h>
//#include <wx/scrolwin.h>
//#include <wx/menu.h>
//#include <wx/panel.h>
//#include <wx/sizer.h>
//#include <vector>
//#include <memory>
//#include <algorithm>
//
//// 前向声明
//class Canvas;
//class CircuitComponent;
//class Wire;
//
//// 元件类型枚举
//enum ComponentType {
//    COMPONENT_AND_GATE,
//    COMPONENT_OR_GATE,
//    COMPONENT_NOT_GATE,
//    COMPONENT_XOR_GATE,
//    COMPONENT_INPUT_PIN,
//    COMPONENT_OUTPUT_PIN
//};
//
//// 点结构，用于坐标计算
//struct Point {
//    int x, y;
//    Point(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
//
//    bool operator==(const Point& other) const {
//        return x == other.x && y == other.y;
//    }
//};
//
//// 电路元件基类
//class CircuitComponent {
//protected:
//    Point m_position;
//    wxString m_name;
//    ComponentType m_type;
//    bool m_selected;
//
//public:
//    CircuitComponent(ComponentType type, const Point& pos)
//        : m_type(type), m_position(pos), m_selected(false) {
//        // 设置元件名称
//        switch (type) {
//        case COMPONENT_AND_GATE: m_name = "AND Gate"; break;
//        case COMPONENT_OR_GATE: m_name = "OR Gate"; break;
//        case COMPONENT_NOT_GATE: m_name = "NOT Gate"; break;
//        case COMPONENT_XOR_GATE: m_name = "XOR Gate"; break;
//        case COMPONENT_INPUT_PIN: m_name = "Input Pin"; break;
//        case COMPONENT_OUTPUT_PIN: m_name = "Output Pin"; break;
//        }
//    }
//
//    virtual ~CircuitComponent() = default;
//
//    // 获取元件边界
//    virtual wxRect GetBounds() const = 0;
//
//    // 绘制元件
//    virtual void Draw(wxDC& dc) = 0;
//
//    // 检查点是否在元件内
//    virtual bool ContainsPoint(const Point& pt) const {
//        return GetBounds().Contains(pt.x, pt.y);
//    }
//
//    // 获取/设置位置
//    const Point& GetPosition() const { return m_position; }
//    void SetPosition(const Point& pos) { m_position = pos; }
//
//    // 获取类型
//    ComponentType GetType() const { return m_type; }
//
//    // 选择状态
//    bool IsSelected() const { return m_selected; }
//    void SetSelected(bool selected) { m_selected = selected; }
//
//    // 获取连接点（用于连线）
//    virtual std::vector<Point> GetConnectionPoints() const = 0;
//
//    // 检查点是否是本元件的连接点
//    virtual bool IsConnectionPoint(const Point& pt) const {
//        for (const auto& cp : GetConnectionPoints()) {
//            if (abs(cp.x - pt.x) <= 5 && abs(cp.y - pt.y) <= 5) {
//                return true;
//            }
//        }
//        return false;
//    }
//};
//
//// 与门
//class AndGate : public CircuitComponent {
//public:
//    AndGate(const Point& pos) : CircuitComponent(COMPONENT_AND_GATE, pos) {}
//
//    wxRect GetBounds() const override {
//        return wxRect(m_position.x - 30, m_position.y - 20, 60, 40);
//    }
//
//    void Draw(wxDC& dc) override {
//        // 保存当前DC状态
//        wxPen oldPen = dc.GetPen();
//        wxBrush oldBrush = dc.GetBrush();
//
//        // 设置绘制样式
//        if (m_selected) {
//            dc.SetPen(wxPen(wxColour(0, 0, 255), 2));
//        }
//        else {
//            dc.SetPen(wxPen(wxColour(0, 0, 0), 1));
//        }
//        dc.SetBrush(wxBrush(wxColour(240, 240, 240)));
//
//        // 绘制与门形状（三角形）
//        wxPoint points[3] = {
//            wxPoint(m_position.x + 20, m_position.y),
//            wxPoint(m_position.x - 30, m_position.y - 20),
//            wxPoint(m_position.x - 30, m_position.y + 20)
//        };
//        dc.DrawPolygon(3, points);
//
//        // 输入线
//        dc.DrawLine(m_position.x - 40, m_position.y - 10, m_position.x - 30, m_position.y - 10);
//        dc.DrawLine(m_position.x - 40, m_position.y + 10, m_position.x - 30, m_position.y + 10);
//
//        // 输出线
//        dc.DrawLine(m_position.x + 20, m_position.y, m_position.x + 30, m_position.y);
//
//        // 绘制连接点（小圆圈）
//        dc.DrawCircle(m_position.x - 40, m_position.y - 10, 3);
//        dc.DrawCircle(m_position.x - 40, m_position.y + 10, 3);
//        dc.DrawCircle(m_position.x + 30, m_position.y, 3);
//
//        // 恢复DC状态
//        dc.SetPen(oldPen);
//        dc.SetBrush(oldBrush);
//    }
//
//    std::vector<Point> GetConnectionPoints() const override {
//        return {
//            Point(m_position.x - 40, m_position.y - 10),  // 输入1
//            Point(m_position.x - 40, m_position.y + 10),  // 输入2
//            Point(m_position.x + 30, m_position.y)        // 输出
//        };
//    }
//};
//
//// 或门
//class OrGate : public CircuitComponent {
//public:
//    OrGate(const Point& pos) : CircuitComponent(COMPONENT_OR_GATE, pos) {}
//
//    wxRect GetBounds() const override {
//        return wxRect(m_position.x - 30, m_position.y - 20, 60, 40);
//    }
//
//    void Draw(wxDC& dc) override {
//        // 保存当前DC状态
//        wxPen oldPen = dc.GetPen();
//        wxBrush oldBrush = dc.GetBrush();
//
//        // 设置绘制样式
//        if (m_selected) {
//            dc.SetPen(wxPen(wxColour(0, 0, 255), 2));
//        }
//        else {
//            dc.SetPen(wxPen(wxColour(0, 0, 0), 1));
//        }
//        dc.SetBrush(wxBrush(wxColour(240, 240, 240)));
//
//        // 绘制或门形状
//        wxPoint points[3] = {
//            wxPoint(m_position.x + 20, m_position.y),
//            wxPoint(m_position.x - 30, m_position.y - 20),
//            wxPoint(m_position.x - 30, m_position.y + 20)
//        };
//        dc.DrawPolygon(3, points);
//
//        // 输入线带圆弧
//        dc.DrawLine(m_position.x - 40, m_position.y - 10, m_position.x - 35, m_position.y - 10);
//        dc.DrawArc(m_position.x - 35, m_position.y - 10, m_position.x - 30, m_position.y - 15,
//            m_position.x - 35, m_position.y - 15);
//
//        dc.DrawLine(m_position.x - 40, m_position.y + 10, m_position.x - 35, m_position.y + 10);
//        dc.DrawArc(m_position.x - 35, m_position.y + 10, m_position.x - 30, m_position.y + 15,
//            m_position.x - 35, m_position.y + 15);
//
//        // 输出线
//        dc.DrawLine(m_position.x + 20, m_position.y, m_position.x + 30, m_position.y);
//
//        // 绘制连接点（小圆圈）
//        dc.DrawCircle(m_position.x - 40, m_position.y - 10, 3);
//        dc.DrawCircle(m_position.x - 40, m_position.y + 10, 3);
//        dc.DrawCircle(m_position.x + 30, m_position.y, 3);
//
//        // 恢复DC状态
//        dc.SetPen(oldPen);
//        dc.SetBrush(oldBrush);
//    }
//
//    std::vector<Point> GetConnectionPoints() const override {
//        return {
//            Point(m_position.x - 40, m_position.y - 10),  // 输入1
//            Point(m_position.x - 40, m_position.y + 10),  // 输入2
//            Point(m_position.x + 30, m_position.y)        // 输出
//        };
//    }
//};
//
//// 非门
//class NotGate : public CircuitComponent {
//public:
//    NotGate(const Point& pos) : CircuitComponent(COMPONENT_NOT_GATE, pos) {}
//
//    wxRect GetBounds() const override {
//        return wxRect(m_position.x - 30, m_position.y - 15, 60, 30);
//    }
//
//    void Draw(wxDC& dc) override {
//        // 保存当前DC状态
//        wxPen oldPen = dc.GetPen();
//        wxBrush oldBrush = dc.GetBrush();
//
//        // 设置绘制样式
//        if (m_selected) {
//            dc.SetPen(wxPen(wxColour(0, 0, 255), 2));
//        }
//        else {
//            dc.SetPen(wxPen(wxColour(0, 0, 0), 1));
//        }
//        dc.SetBrush(wxBrush(wxColour(240, 240, 240)));
//
//        // 绘制非门形状
//        wxPoint points[3] = {
//            wxPoint(m_position.x + 20, m_position.y),
//            wxPoint(m_position.x - 20, m_position.y - 15),
//            wxPoint(m_position.x - 20, m_position.y + 15)
//        };
//        dc.DrawPolygon(3, points);
//
//        // 输入线
//        dc.DrawLine(m_position.x - 40, m_position.y, m_position.x - 20, m_position.y);
//
//        // 输出线和小圆
//        dc.DrawLine(m_position.x + 20, m_position.y, m_position.x + 25, m_position.y);
//        dc.DrawCircle(m_position.x + 30, m_position.y, 5);
//
//        // 绘制连接点（小圆圈）
//        dc.DrawCircle(m_position.x - 40, m_position.y, 3);
//        dc.DrawCircle(m_position.x + 30, m_position.y, 3);
//
//        // 恢复DC状态
//        dc.SetPen(oldPen);
//        dc.SetBrush(oldBrush);
//    }
//
//    std::vector<Point> GetConnectionPoints() const override {
//        return {
//            Point(m_position.x - 40, m_position.y),  // 输入
//            Point(m_position.x + 30, m_position.y)   // 输出
//        };
//    }
//};
//
//// 输入引脚
//class InputPin : public CircuitComponent {
//public:
//    InputPin(const Point& pos) : CircuitComponent(COMPONENT_INPUT_PIN, pos) {}
//
//    wxRect GetBounds() const override {
//        return wxRect(m_position.x - 20, m_position.y - 10, 40, 20);
//    }
//
//    void Draw(wxDC& dc) override {
//        // 保存当前DC状态
//        wxPen oldPen = dc.GetPen();
//        wxBrush oldBrush = dc.GetBrush();
//
//        // 设置绘制样式
//        if (m_selected) {
//            dc.SetPen(wxPen(wxColour(0, 0, 255), 2));
//        }
//        else {
//            dc.SetPen(wxPen(wxColour(0, 0, 0), 1));
//        }
//        dc.SetBrush(wxBrush(wxColour(255, 255, 200)));
//
//        // 绘制输入引脚
//        dc.DrawRectangle(m_position.x - 15, m_position.y - 10, 15, 20);
//        dc.DrawLine(m_position.x, m_position.y, m_position.x + 20, m_position.y);
//        dc.DrawText("I", m_position.x - 12, m_position.y - 8);
//
//        // 绘制连接点（小圆圈）
//        dc.DrawCircle(m_position.x + 20, m_position.y, 3);
//
//        // 恢复DC状态
//        dc.SetPen(oldPen);
//        dc.SetBrush(oldBrush);
//    }
//
//    std::vector<Point> GetConnectionPoints() const override {
//        return { Point(m_position.x + 20, m_position.y) };  // 输出
//    }
//};
//
//// 输出引脚
//class OutputPin : public CircuitComponent {
//public:
//    OutputPin(const Point& pos) : CircuitComponent(COMPONENT_OUTPUT_PIN, pos) {}
//
//    wxRect GetBounds() const override {
//        return wxRect(m_position.x - 20, m_position.y - 10, 40, 20);
//    }
//
//    void Draw(wxDC& dc) override {
//        // 保存当前DC状态
//        wxPen oldPen = dc.GetPen();
//        wxBrush oldBrush = dc.GetBrush();
//
//        // 设置绘制样式
//        if (m_selected) {
//            dc.SetPen(wxPen(wxColour(0, 0, 255), 2));
//        }
//        else {
//            dc.SetPen(wxPen(wxColour(0, 0, 0), 1));
//        }
//        dc.SetBrush(wxBrush(wxColour(200, 255, 200)));
//
//        // 绘制输出引脚
//        dc.DrawRectangle(m_position.x, m_position.y - 10, 15, 20);
//        dc.DrawLine(m_position.x - 20, m_position.y, m_position.x, m_position.y);
//        dc.DrawText("O", m_position.x + 3, m_position.y - 8);
//
//        // 绘制连接点（小圆圈）
//        dc.DrawCircle(m_position.x - 20, m_position.y, 3);
//
//        // 恢复DC状态
//        dc.SetPen(oldPen);
//        dc.SetBrush(oldBrush);
//    }
//
//    std::vector<Point> GetConnectionPoints() const override {
//        return { Point(m_position.x - 20, m_position.y) };  // 输入
//    }
//};
//
//// 导线类
//class Wire {
//private:
//    Point m_start;
//    Point m_end;
//    bool m_selected;
//
//public:
//    Wire(const Point& start, const Point& end)
//        : m_start(start), m_end(end), m_selected(false) {
//    }
//
//    void Draw(wxDC& dc) {
//        wxPen oldPen = dc.GetPen();
//
//        if (m_selected) {
//            dc.SetPen(wxPen(wxColour(255, 0, 0), 2));
//        }
//        else {
//            dc.SetPen(wxPen(wxColour(0, 0, 0), 1));
//        }
//
//        dc.DrawLine(m_start.x, m_start.y, m_end.x, m_end.y);
//
//        dc.SetPen(oldPen);
//    }
//
//    // 检查点是否靠近导线（用于选择）
//    bool IsNearPoint(const Point& pt, int tolerance = 5) const {
//        // 计算点到线段的距离
//        int x0 = pt.x, y0 = pt.y;
//        int x1 = m_start.x, y1 = m_start.y;
//        int x2 = m_end.x, y2 = m_end.y;
//
//        int dx = x2 - x1;
//        int dy = y2 - y1;
//
//        if (dx == 0 && dy == 0) {
//            // 导线是一个点
//            return (abs(x0 - x1) <= tolerance && abs(y0 - y1) <= tolerance);
//        }
//
//        // 计算投影比例
//        int t = ((x0 - x1) * dx + (y0 - y1) * dy);
//        int lenSq = dx * dx + dy * dy;
//        t = wxMax(0, wxMin(lenSq, t));
//
//        // 计算投影点
//        int projX = x1 + (t * dx) / lenSq;
//        int projY = y1 + (t * dy) / lenSq;
//
//        // 计算距离
//        int distX = x0 - projX;
//        int distY = y0 - projY;
//        int distanceSq = distX * distX + distY * distY;
//
//        return distanceSq <= tolerance * tolerance;
//    }
//
//    // 选择状态
//    bool IsSelected() const { return m_selected; }
//    void SetSelected(bool selected) { m_selected = selected; }
//
//    // 获取端点
//    const Point& GetStart() const { return m_start; }
//    const Point& GetEnd() const { return m_end; }
//    void SetEnd(const Point& end) { m_end = end; }
//
//    // 检查是否与某个元件相连
//    bool IsConnectedTo(const CircuitComponent* comp) const {
//        if (!comp) return false;
//        return comp->IsConnectionPoint(m_start) || comp->IsConnectionPoint(m_end);
//    }
//};
//
//// 画布类，负责绘制和交互
//class Canvas : public wxScrolledWindow {
//private:
//    std::vector<std::unique_ptr<CircuitComponent>> m_components;
//    std::vector<std::unique_ptr<Wire>> m_wires;
//
//    // 拖拽状态
//    bool m_dragging;
//    bool m_drawingWire;
//    CircuitComponent* m_selectedComponent;
//    Wire* m_currentWire;
//    Point m_dragStart;
//    Point m_offset;
//    ComponentType m_pendingComponent;
//
//public:
//    Canvas(wxWindow* parent) : wxScrolledWindow(parent),
//        m_dragging(false), m_drawingWire(false),
//        m_selectedComponent(nullptr), m_currentWire(nullptr),
//        m_pendingComponent(COMPONENT_AND_GATE) {
//        SetScrollRate(20, 20);
//        SetBackgroundColour(wxColour(255, 255, 255));
//
//        // 绑定事件
//        Bind(wxEVT_PAINT, &Canvas::OnPaint, this);
//        Bind(wxEVT_LEFT_DOWN, &Canvas::OnLeftDown, this);
//        Bind(wxEVT_LEFT_UP, &Canvas::OnLeftUp, this);
//        Bind(wxEVT_MOTION, &Canvas::OnMouseMove, this);
//        Bind(wxEVT_RIGHT_DOWN, &Canvas::OnRightDown, this);
//    }
//
//    // 设置待放置的元件类型
//    void SetPendingComponent(ComponentType type) {
//        m_pendingComponent = type;
//        m_selectedComponent = nullptr;
//        DeselectAll();
//        Refresh();
//    }
//
//    // 取消所有选择
//    void DeselectAll() {
//        for (auto& comp : m_components) {
//            comp->SetSelected(false);
//        }
//        for (auto& wire : m_wires) {
//            wire->SetSelected(false);
//        }
//        m_selectedComponent = nullptr;
//    }
//
//private:
//    // 绘制画布
//    void OnPaint(wxPaintEvent& event) {
//        wxPaintDC dc(this);
//        PrepareDC(dc);
//
//        // 绘制网格
//        DrawGrid(dc);
//
//        // 绘制导线
//        for (auto& wire : m_wires) {
//            wire->Draw(dc);
//        }
//
//        // 绘制当前正在绘制的导线
//        if (m_drawingWire && m_currentWire) {
//            m_currentWire->Draw(dc);
//        }
//
//        // 绘制元件
//        for (auto& comp : m_components) {
//            comp->Draw(dc);
//        }
//    }
//
//    // 绘制网格
//    void DrawGrid(wxDC& dc) {
//        int gridSize = 20;
//        wxSize size = GetClientSize();
//        int virtWidth = 2000;  // 虚拟宽度
//        int virtHeight = 2000; // 虚拟高度
//
//        // 调整坐标系以匹配滚动位置
//        int xScroll, yScroll;
//        GetViewStart(&xScroll, &yScroll);
//        xScroll *= gridSize;
//        yScroll *= gridSize;
//
//        // 绘制浅色网格线
//        dc.SetPen(wxPen(wxColour(220, 220, 220), 1));
//        for (int x = 0; x < virtWidth; x += gridSize) {
//            dc.DrawLine(x - xScroll, 0, x - xScroll, virtHeight - yScroll);
//        }
//        for (int y = 0; y < virtHeight; y += gridSize) {
//            dc.DrawLine(0, y - yScroll, virtWidth - xScroll, y - yScroll);
//        }
//
//        // 绘制深色主网格线（每5个小网格）
//        dc.SetPen(wxPen(wxColour(180, 180, 180), 1));
//        for (int x = 0; x < virtWidth; x += gridSize * 5) {
//            dc.DrawLine(x - xScroll, 0, x - xScroll, virtHeight - yScroll);
//        }
//        for (int y = 0; y < virtHeight; y += gridSize * 5) {
//            dc.DrawLine(0, y - yScroll, virtWidth - xScroll, y - yScroll);
//        }
//
//        // 绘制原点
//        dc.SetPen(wxPen(wxColour(0, 0, 0), 2));
//        dc.DrawLine(0 - xScroll, 10 - yScroll, 0 - xScroll, -10 - yScroll);
//        dc.DrawLine(-10 - xScroll, 0 - yScroll, 10 - xScroll, 0 - yScroll);
//    }
//
//    // 鼠标左键按下事件
//    void OnLeftDown(wxMouseEvent& event) {
//        Point pos = GetScrolledPosition(event.GetX(), event.GetY());
//
//        // 如果有待放置的元件，创建并放置
//        if (m_pendingComponent != COMPONENT_AND_GATE || !m_components.empty()) {
//            CreateComponentAt(pos);
//            m_pendingComponent = COMPONENT_AND_GATE; // 重置
//            return;
//        }
//
//        // 检查是否点击了元件
//        m_selectedComponent = FindComponentAt(pos);
//        if (m_selectedComponent) {
//            DeselectAll();
//            m_selectedComponent->SetSelected(true);
//            m_dragStart = pos;
//            m_offset.x = pos.x - m_selectedComponent->GetPosition().x;
//            m_offset.y = pos.y - m_selectedComponent->GetPosition().y;
//            m_dragging = true;
//            Refresh();
//            return;
//        }
//
//        // 检查是否点击了导线
//        Wire* wire = FindWireNear(pos);
//        if (wire) {
//            DeselectAll();
//            wire->SetSelected(true);
//            Refresh();
//            return;
//        }
//
//        // 开始绘制新导线（只有点击连接点才能开始）
//        CircuitComponent* comp = FindComponentWithConnectionPoint(pos);
//        if (comp) {
//            m_drawingWire = true;
//            m_currentWire = new Wire(pos, pos);
//        }
//        else {
//            DeselectAll();
//            Refresh();
//        }
//    }
//
//    // 鼠标左键释放事件
//    void OnLeftUp(wxMouseEvent& event) {
//        if (m_dragging) {
//            m_dragging = false;
//            return;
//        }
//
//        // 完成导线绘制
//        if (m_drawingWire && m_currentWire) {
//            Point endPos = GetScrolledPosition(event.GetX(), event.GetY());
//
//            // 检查终点是否是连接点
//            if (FindComponentWithConnectionPoint(endPos)) {
//                m_currentWire->SetEnd(endPos);
//                m_wires.push_back(std::unique_ptr<Wire>(m_currentWire));
//            }
//            else {
//                delete m_currentWire; // 未完成的导线不保存
//            }
//
//            m_drawingWire = false;
//            m_currentWire = nullptr;
//            Refresh();
//        }
//    }
//
//    // 鼠标移动事件
//    void OnMouseMove(wxMouseEvent& event) {
//        if (m_dragging && m_selectedComponent) {
//            Point pos = GetScrolledPosition(event.GetX(), event.GetY());
//            m_selectedComponent->SetPosition(Point(pos.x - m_offset.x, pos.y - m_offset.y));
//            Refresh();
//            return;
//        }
//
//        // 更新正在绘制的导线
//        if (m_drawingWire && m_currentWire) {
//            Point pos = GetScrolledPosition(event.GetX(), event.GetY());
//            m_currentWire->SetEnd(pos);
//            Refresh();
//        }
//    }
//
//    // 鼠标右键事件（用于删除选中的元素）
//    void OnRightDown(wxMouseEvent& event) {
//        Point pos = GetScrolledPosition(event.GetX(), event.GetY());
//
//        // 检查是否点击了元件
//        CircuitComponent* comp = FindComponentAt(pos);
//        if (comp) {
//            // 删除与该元件相连的所有导线
//            RemoveWiresConnectedTo(comp);
//
//            // 删除元件
//            for (auto it = m_components.begin(); it != m_components.end(); ++it) {
//                if (it->get() == comp) {
//                    m_components.erase(it);
//                    Refresh();
//                    return;
//                }
//            }
//        }
//
//        // 检查是否点击了导线
//        Wire* wire = FindWireNear(pos);
//        if (wire) {
//            for (auto it = m_wires.begin(); it != m_wires.end(); ++it) {
//                if (it->get() == wire) {
//                    m_wires.erase(it);
//                    Refresh();
//                    return;
//                }
//            }
//        }
//    }
//
//    // 获取滚动后的位置
//    Point GetScrolledPosition(int x, int y) {
//        int xScroll, yScroll;
//        GetViewStart(&xScroll, &yScroll);
//        return Point(x + xScroll * 20, y + yScroll * 20);
//    }
//
//    // 查找指定位置的元件
//    CircuitComponent* FindComponentAt(const Point& pos) {
//        for (auto& comp : m_components) {
//            if (comp->ContainsPoint(pos)) {
//                return comp.get();
//            }
//        }
//        return nullptr;
//    }
//
//    // 查找包含指定连接点的元件
//    CircuitComponent* FindComponentWithConnectionPoint(const Point& pos) {
//        for (auto& comp : m_components) {
//            if (comp->IsConnectionPoint(pos)) {
//                return comp.get();
//            }
//        }
//        return nullptr;
//    }
//
//    // 查找指定位置附近的导线
//    Wire* FindWireNear(const Point& pos) {
//        for (auto& wire : m_wires) {
//            if (wire->IsNearPoint(pos)) {
//                return wire.get();
//            }
//        }
//        return nullptr;
//    }
//
//    // 删除与指定元件相连的所有导线
//    void RemoveWiresConnectedTo(const CircuitComponent* comp) {
//        if (!comp) return;
//
//        auto it = m_wires.begin();
//        while (it != m_wires.end()) {
//            if ((*it)->IsConnectedTo(comp)) {
//                it = m_wires.erase(it);
//            }
//            else {
//                ++it;
//            }
//        }
//    }
//
//    // 创建元件
//    void CreateComponentAt(const Point& pos) {
//        switch (m_pendingComponent) {
//        case COMPONENT_AND_GATE:
//            m_components.push_back(std::make_unique<AndGate>(pos));
//            break;
//        case COMPONENT_OR_GATE:
//            m_components.push_back(std::make_unique<OrGate>(pos));
//            break;
//        case COMPONENT_NOT_GATE:
//            m_components.push_back(std::make_unique<NotGate>(pos));
//            break;
//        case COMPONENT_INPUT_PIN:
//            m_components.push_back(std::make_unique<InputPin>(pos));
//            break;
//        case COMPONENT_OUTPUT_PIN:
//            m_components.push_back(std::make_unique<OutputPin>(pos));
//            break;
//        default:
//            break;
//        }
//        Refresh();
//    }
//};
//
//// 主窗口类
//class MainFrame : public wxFrame {
//private:
//    wxTreeCtrl* m_treeCtrl;
//    Canvas* m_canvas;
//
//public:
//    MainFrame(const wxString& title)
//        : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(1024, 768)) {
//        // 创建菜单栏
//        CreateMenuBar();
//
//        // 创建状态栏
//        CreateStatusBar(1);
//        SetStatusText("Ready");
//
//        // 创建分割窗口
//        wxSplitterWindow* splitter = new wxSplitterWindow(this, wxID_ANY,
//            wxDefaultPosition, wxDefaultSize, wxSP_LIVE_UPDATE);
//
//        // 左侧面板（树状视图）
//        wxPanel* leftPanel = new wxPanel(splitter);
//        wxBoxSizer* leftSizer = new wxBoxSizer(wxVERTICAL);
//
//        m_treeCtrl = new wxTreeCtrl(leftPanel, wxID_ANY,
//            wxDefaultPosition, wxDefaultSize,
//            wxTR_DEFAULT_STYLE | wxTR_HAS_BUTTONS);
//        leftSizer->Add(m_treeCtrl, 1, wxEXPAND | wxALL, 5);
//        leftPanel->SetSizer(leftSizer);
//
//        // 右侧面板（画布）
//        m_canvas = new Canvas(splitter);
//
//        // 分割窗口
//        splitter->SplitVertically(leftPanel, m_canvas, 250);
//        splitter->SetMinimumPaneSize(150);
//
//        // 初始化树状视图
//        InitTreeCtrl();
//
//        // 绑定树节点选择事件
//        m_treeCtrl->Bind(wxEVT_TREE_SEL_CHANGED, &MainFrame::OnTreeItemSelected, this);
//    }
//
//private:
//    // 创建菜单栏
//    void CreateMenuBar() {
//        wxMenu* fileMenu = new wxMenu;
//        fileMenu->Append(wxID_NEW, "&New\tCtrl+N", "Create new circuit");
//        fileMenu->Append(wxID_OPEN, "&Open\tCtrl+O", "Open circuit file");
//        fileMenu->Append(wxID_SAVE, "&Save\tCtrl+S", "Save circuit file");
//        fileMenu->AppendSeparator();
//        fileMenu->Append(wxID_EXIT, "E&xit\tCtrl+Q", "Exit application");
//
//        wxMenuBar* menuBar = new wxMenuBar;
//        menuBar->Append(fileMenu, "&File");
//        SetMenuBar(menuBar);
//
//        // 绑定菜单事件
//        Bind(wxEVT_MENU, &MainFrame::OnExit, this, wxID_EXIT);
//    }
//
//    // 初始化树状视图
//    void InitTreeCtrl() {
//        wxTreeItemId rootId = m_treeCtrl->AddRoot("Components");
//
//        wxTreeItemId gatesId = m_treeCtrl->AppendItem(rootId, "Gates");
//        m_treeCtrl->AppendItem(gatesId, "AND Gate", 0);
//        m_treeCtrl->AppendItem(gatesId, "OR Gate", 0);
//        m_treeCtrl->AppendItem(gatesId, "NOT Gate", 0);
//
//        wxTreeItemId pinsId = m_treeCtrl->AppendItem(rootId, "Pins");
//        m_treeCtrl->AppendItem(pinsId, "Input Pin", 0);
//        m_treeCtrl->AppendItem(pinsId, "Output Pin", 0);
//
//        m_treeCtrl->Expand(rootId);
//        m_treeCtrl->Expand(gatesId);
//        m_treeCtrl->Expand(pinsId);
//    }
//
//    // 树节点选择事件
//    void OnTreeItemSelected(wxTreeEvent& event) {
//        wxString itemText = m_treeCtrl->GetItemText(event.GetItem());
//
//        // 根据选择的节点设置待放置的元件
//        if (itemText == "AND Gate") {
//            m_canvas->SetPendingComponent(COMPONENT_AND_GATE);
//            SetStatusText("Click on canvas to place AND Gate");
//        }
//        else if (itemText == "OR Gate") {
//            m_canvas->SetPendingComponent(COMPONENT_OR_GATE);
//            SetStatusText("Click on canvas to place OR Gate");
//        }
//        else if (itemText == "NOT Gate") {
//            m_canvas->SetPendingComponent(COMPONENT_NOT_GATE);
//            SetStatusText("Click on canvas to place NOT Gate");
//        }
//        else if (itemText == "Input Pin") {
//            m_canvas->SetPendingComponent(COMPONENT_INPUT_PIN);
//            SetStatusText("Click on canvas to place Input Pin");
//        }
//        else if (itemText == "Output Pin") {
//            m_canvas->SetPendingComponent(COMPONENT_OUTPUT_PIN);
//            SetStatusText("Click on canvas to place Output Pin");
//        }
//    }
//
//    // 退出事件
//    void OnExit(wxCommandEvent& event) {
//        Close(true);
//    }
//};
//
//// 应用程序类
//class LogisimApp : public wxApp {
//public:
//    virtual bool OnInit() override {
//        MainFrame* frame = new MainFrame("Logisim-like Editor");
//        frame->Show(true);
//        return true;
//    }
//};
//
//wxIMPLEMENT_APP(LogisimApp);
