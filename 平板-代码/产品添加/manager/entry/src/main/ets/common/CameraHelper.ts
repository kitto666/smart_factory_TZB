import common from '@ohos.app.ability.common';
import camera from '@ohos.multimedia.camera';
import image from '@ohos.multimedia.image';
import fileio from '@ohos.fileio';
import Log from '../util/Log';
import DateTimeUtil from '../util/DateTimeUtil'
import Constant from '../common/Constant'

const TAG: string = 'mw_CameraHelper: '
const CameraSize = {
    WIDTH: 1920,
    HEIGHT: 1080
}

export default class CameraHelper {
    private mContext: any
    private cameraManager: camera.CameraManager = undefined
    private cameraOutputCapability: camera.CameraOutputCapability = undefined
    private cameraDevice: camera.CameraDevice = undefined
    private cameraInput: camera.CameraInput = undefined
    private previewOutput: camera.PreviewOutput = undefined
    private photoOutput: camera.PhotoOutput = undefined
    private captureSession: camera.CaptureSession = undefined
    private imageReceiver: image.ImageReceiver = undefined
    private handleTakePicture: (msg: string) => void = undefined
    private hasCameraInitialized: boolean = false

    constructor(context: common.Context) {
        this.mContext = context

        this.imageReceiver = image.createImageReceiver(CameraSize.WIDTH, CameraSize.HEIGHT, 4, 8)
        this.imageReceiver.on('imageArrival', () => {
            this.imageReceiver.readNextImage().then((image: image.Image) => {
                image.getComponent(4, (err, img) => {
                    if (err) {
                        Log.error(TAG + `failed to get valid buffer`)
                        return
                    }
                    let buffer = new ArrayBuffer(4096)
                    if (img.byteBuffer) {
                        buffer = img.byteBuffer
                    } else {
                        Log.error(TAG + 'img.byteBuffer is undefined')
                    }

                    this.saveImage2SandBox(buffer, image)
                })
            })
        })
    }

    /**
     * 初始化相机
     * @param previewSurfaceId 实时预览surfaceId
     */
    public async createCamera(previewSurfaceId: string): Promise<void> {
        if (this.hasCameraInitialized) {
            Log.info(TAG + 'createCamera. camera has initialized.')
            return
        }
        this.cameraManager = camera.getCameraManager(this.mContext)
        let cameraDevices: Array<camera.CameraDevice> = this.cameraManager.getSupportedCameras();
        Log.info(TAG + 'start createCamera. cameraDevices size: ' + cameraDevices.length)
        if (cameraDevices.length === 0) {
            Log.error(TAG + 'no camera device found. return')
            return
        }
        //获取指定相机设备
        this.cameraDevice = cameraDevices[Constant.CAMERA_ID]
        try {
            this.cameraInput = this.cameraManager.createCameraInput(this.cameraDevice)
            this.cameraInput.open(err => {
                //开启相机
                if (err) {
                    Log.error(TAG + 'open camera error. code: ' + err.code)
                    this.hasCameraInitialized = false
                    return
                }
                this.cameraOutputCapability = this.cameraManager.getSupportedOutputCapability(this.cameraDevice)
                //获取预览输出流
                let previewProfile = this.cameraOutputCapability.previewProfiles[Constant.CAMERA_ID]
                console.info("zhu--previewProfile-"+JSON.stringify(this.cameraOutputCapability.previewProfiles))
                this.previewOutput = this.cameraManager.createPreviewOutput(previewProfile, previewSurfaceId)

                //获取图片输出流
                let photoProfile = this.cameraOutputCapability.photoProfiles[Constant.CAMERA_ID]
                this.imageReceiver.getReceivingSurfaceId().then((photoSurfaceId: string) => {
                    this.photoOutput = this.cameraManager.createPhotoOutput(photoProfile, photoSurfaceId)

                    //创建captureSession
                    this.captureSession = this.cameraManager.createCaptureSession()
                    this.captureSession.beginConfig()
                    this.captureSession.addInput(this.cameraInput)
                    this.captureSession.addOutput(this.previewOutput)
                    this.captureSession.addOutput(this.photoOutput)
                    this.captureSession.commitConfig(err => {
                        if (err) {
                            Log.error(TAG + 'commitConfig error. code: ' + err.code)
                            return
                        }
                        this.captureSession.start()
                        this.hasCameraInitialized = true
                        Log.info(TAG + 'createCamera success.')
                    })
                }).catch(err => {
                    Log.error(TAG + 'createPhotoOutput failed.')
                })
            })
        } catch (err) {
            Log.error(TAG + 'createCamera err. code: ' + err.code)
        }
    }

    public async takePicture() {
        let photoSetting = {
            rotation: camera.ImageRotation.ROTATION_0,
            quality: camera.QualityLevel.QUALITY_LEVEL_MEDIUM
        }
        this.photoOutput.capture(photoSetting).then(() => {
            Log.info(TAG + 'capture photo success.')
        }).catch(err => {
            Log.info(TAG + 'capture photo err. code: ' + err.code)
        })
    }

    public async delImgFromSandBox(imgPath: string) {
        fileio.unlink(imgPath) //删除沙箱图片
    }

    /**
     * 保存图片输出流到沙箱(文件权限可修改)
     * @param buffer
     * @param img
     */
    private async saveImage2SandBox(buffer: ArrayBuffer, img: image.Image) {
        let dateTimeUtil: DateTimeUtil = new DateTimeUtil()
        let imagePath = `${this.mContext.filesDir.split('files')[0]}cache/${dateTimeUtil.getDate()}_${dateTimeUtil.getTime()}.jpg`
        Log.info(TAG + 'saveImage2SandBox. imagePath: ' + imagePath)
        let fd = fileio.openSync(imagePath, 0o100 | 0o2, 0o666);
        fileio.writeSync(fd, buffer)
        await img.release()

        Log.info(TAG + 'saveImage2SandBox. success.')
        if (this.handleTakePicture) {
            this.handleTakePicture(imagePath)
        }
    }

    public async releaseCamera() {
        if (!this.hasCameraInitialized) {
            return
        }
        Log.info(TAG + 'releaseCamera. called.')
        await this.cameraInput?.close()
        await this.previewOutput?.release()
        await this.photoOutput?.release()
        //        await this.captureSession?.stop()
        await this.captureSession?.release()
        this.hasCameraInitialized = false
    }

    setTakePictureCallback(callback) {
        this.handleTakePicture = callback
    }
}