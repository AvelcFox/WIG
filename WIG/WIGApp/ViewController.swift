import UIKit
import MetalKit

class ViewController: UIViewController, MTKViewDelegate {

    private var mtkView: MTKView!
    private var runTestButton: UIButton!

    private var cubeInstance: OpaquePointer? // OpaquePointer is the Swift equivalent of a C pointer
    private var isRunning = false

    override func viewDidLoad() {
        super.viewDidLoad()

        // 1. Set up the MTKView for rendering
        mtkView = MTKView()
        mtkView.translatesAutoresizingMaskIntoConstraints = false
        view.addSubview(mtkView)

        guard let defaultDevice = MTLCreateSystemDefaultDevice() else {
            fatalError("Metal is not supported on this device")
        }
        mtkView.device = defaultDevice
        mtkView.delegate = self

        // 2. Set up the button to start the test
        runTestButton = UIButton(type: .system)
        runTestButton.translatesAutoresizingMaskIntoConstraints = false
        runTestButton.setTitle("Run DX9 Cube Test", for: .normal)
        runTestButton.addTarget(self, action: #selector(runTestTapped), for: .touchUpInside)
        view.addSubview(runTestButton)

        // 3. Set up layout constraints
        NSLayoutConstraint.activate([
            mtkView.topAnchor.constraint(equalTo: view.topAnchor),
            mtkView.leadingAnchor.constraint(equalTo: view.leadingAnchor),
            mtkView.trailingAnchor.constraint(equalTo: view.trailingAnchor),
            mtkView.bottomAnchor.constraint(equalTo: runTestButton.topAnchor, constant: -20),

            runTestButton.centerXAnchor.constraint(equalTo: view.centerXAnchor),
            runTestButton.bottomAnchor.constraint(equalTo: view.safeAreaLayoutGuide.bottomAnchor, constant: -20)
        ])

        // 4. Initialize the native cube module
        cubeInstance = createCube()

        // Pass the MTKView instance to the native code as a "window handle"
        let windowHandle = Unmanaged.passUnretained(mtkView!).toOpaque()
        let success = initializeCube(cubeInstance, windowHandle)

        if !success {
            runTestButton.setTitle("Initialization Failed", for: .disabled)
            runTestButton.isEnabled = false
        }
    }

    @objc func runTestTapped() {
        isRunning.toggle()
        let title = isRunning ? "Stop Test" : "Run DX9 Cube Test"
        runTestButton.setTitle(title, for: .normal)
    }

    // MARK: - MTKViewDelegate

    func mtkView(_ view: MTKView, drawableSizeWillChange size: CGSize) {
        // This would handle resizing in a real app
    }

    func draw(in view: MTKView) {
        // This delegate method is called on every frame.
        // We drive the native render loop from here.
        if isRunning {
            renderCube(cubeInstance)
        }
    }

    deinit {
        // Clean up the native object when the view controller is deallocated
        destroyCube(cubeInstance)
    }
}
